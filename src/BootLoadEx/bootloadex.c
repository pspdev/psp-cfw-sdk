/*
 * This file is part of PRO CFW.

 * PRO CFW is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.

 * PRO CFW is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with PRO CFW. If not, see <http://www.gnu.org/licenses/ .
 */

#include <string.h>
#include <pspextratypes.h>

#include <cfwmacros.h>
#include <systemctrl.h>
#include <systemctrl_se.h>
#include "bootloadex.h"
#include <rebootexconfig.h>


int psp_model = PSP_1000;
u32 reboot_end = REBOOT_TEXT+0x20000; // 128KB at most
u32 loadcore_text = 0;
BootLoadExConfig* ble_config;
BootFileList* boot_files = (BootFileList*)BOOT_FILE_LIST_ADDR;

// sceBoot Main Function
int (* sceBoot)(int, int, int, int, int, int, int) = (void *)(REBOOT_TEXT);

// Instruction Cache Invalidator
void (* sceBootIcacheInvalidateAll)(void) = NULL;

// Data Cache Invalidator
void (* sceBootDacheWritebackInvalidateAll)(void) = NULL;

// Sony PRX Decrypter Function Pointer
int (* origPRXDecrypt)(void *, unsigned int, unsigned int *) = NULL;
int (* origCheckExecFile)(unsigned char * addr, void * arg2) = NULL;

// UnpackBootConfig
int (* UnpackBootConfig)(char * buffer, int length) = NULL;
u32 UnpackBootConfigCall = 0;
u32 UnpackBootConfigArg = 0;

// rtm module flag
int rebootmodule_open = 0;

#define LOADCORE_DEFAULT_SCAN_SIZE 0x8000
static u32 loadcore_scan_size = LOADCORE_DEFAULT_SCAN_SIZE;

static const struct {
    u32 decrypt;
    u32 check;
    u32 scan_size;
} memlmd_nids[] = {
    { 0xEF73E85B, 0x6192F715, 0x8000 }, // 6.60/6.61
    { 0xE42AFE2E, 0x3F2AC9C6, 0x8000 }, // 6.39
    { 0xCA560AA6, 0x2E208358, 0x9000 }, // 6.20
    { 0xE69BF9BA, 0x1200FC00, 0x9000 }, // 5.70
    { 0xB05E960B, 0x2159F4BB, 0x9000 }, // 5.00/5.50
    { 0xA8725610, 0x555A06BC, 0x9000 }, // 4.20
    { 0xA54D51D2, 0xE74BE02B, 0x9000 }, // 4.01
    { 0x7CF1CD3E, 0x323366CA, 0x9000 } // earliest
};


// Invalidate Instruction and Data Cache
void flushCache(void) {
    // Invalidate Data Cache
    sceBootDacheWritebackInvalidateAll();
    // Invalidate Instruction Cache
    sceBootIcacheInvalidateAll();
}

void xor_cipher(u8* data, u32 size, u8* key, u32 key_size)
{
    u32 i;

    for (i = 0; i < size; i++)
    {
        data[i] ^= key[i % key_size];
    }
}

// Custom PRX Support
int PRXDecryptPatched(PSPHeader* prx, unsigned int size, unsigned int * newsize)
{
    // Custom Packed PRX File
    if ( (VREAD8((u32)prx + 0x150) == 0x1F && VREAD8((u32)prx + 0x151) == 0x8B) // GZIP
            || prx->oe_tag == OE_TAG_PRO // PRO-type PRX
            || prx->oe_tag == OE_TAG_LME // ME-type PRX
    ) {

        if (ble_config->extraPRXDecrypt) { // decrypt ME firmware file
            ble_config->extraPRXDecrypt(prx, size, newsize);
        }

        // Read GZIP Size
        *newsize = prx->comp_size;

        // Remove PRX Header
        memcpy(prx, (u8*)prx + 0x150, prx->comp_size);

        // Fake Decrypt Success
        return 0;
    }

    // Decrypt Sony PRX Files
    return origPRXDecrypt(prx, size, newsize);
}


int CheckExecFilePatched(unsigned char * addr, void * arg2) {
    if (ble_config->boot_storage == FLASH_BOOT) {
        //scan structure
        //6.31 kernel modules use type 3 PRX... 0xd4~0x10C is zero padded
        int pos = 0; for(; pos < 0x38; pos++) {
            //nonzero byte encountered
            if(addr[pos + 212]) {
                //forward to unsign function?
                return origCheckExecFile(addr, arg2);
            }
        }
    }

    if (ble_config->extraCheckExecFile) {
        ble_config->extraCheckExecFile(addr, arg2);
    }

    //return success
    return 0;
}

void unPatchLoadCorePRXDecrypt() {
    u32 decrypt_call = JAL(PRXDecryptPatched);
    u32 text_addr = loadcore_text;
    u32 top_addr = text_addr+loadcore_scan_size;

    for (u32 addr = text_addr; addr<top_addr; addr+=4) {
        if (VREAD32(addr) == decrypt_call) {
			MAKE_CALL(addr, origPRXDecrypt);
        }
    }

}

void unPatchLoadCoreCheckExec() {
    u32 check_call = JAL(CheckExecFilePatched);
    u32 text_addr = loadcore_text;
    u32 top_addr = text_addr+loadcore_scan_size;

    for (u32 addr = text_addr; addr<top_addr; addr+=4) {
        if (VREAD32(addr) == check_call) {
			MAKE_CALL(addr, origCheckExecFile);
        }
    }

}

void patchLoadCore(u32 module_start) {

    // Start near the beginning of loadcore; the entry point varies by firmware.
    u32 text_addr = module_start-0xAF8;
    u32 top_addr = text_addr+LOADCORE_DEFAULT_SCAN_SIZE;

    // The imports identify the firmware's memlmd NID set without a version check.
    origPRXDecrypt = NULL;
    origCheckExecFile = NULL;
    loadcore_scan_size = LOADCORE_DEFAULT_SCAN_SIZE;
    for (unsigned int i = 0; i < NELEMS(memlmd_nids); i++) {
        top_addr = text_addr + memlmd_nids[i].scan_size;
        u32 decrypt = FindImportRange("memlmd", memlmd_nids[i].decrypt, text_addr, top_addr);
        u32 check = FindImportRange("memlmd", memlmd_nids[i].check, text_addr, top_addr);
        if (decrypt || check) {
            loadcore_scan_size = memlmd_nids[i].scan_size;
            origPRXDecrypt = (void *)decrypt;
            origCheckExecFile = (void *)check;
            break;
        }
    }
    top_addr = text_addr + loadcore_scan_size;

    u32 decrypt_call = JAL(origPRXDecrypt);
    u32 check_call = JAL(origCheckExecFile);

    int devkit_patched = 0;

    // Hook Signcheck Function Calls
    for (u32 addr = text_addr; addr<top_addr; addr+=4) {
        u32 data = VREAD32(addr);
        if (origPRXDecrypt && data == decrypt_call) {
			MAKE_CALL(addr, PRXDecryptPatched);

		} else if (origCheckExecFile && data == check_call) {
			MAKE_CALL(addr, CheckExecFilePatched);

		} else if (!devkit_patched && data == 0x24040015) {
            // Don't break on unresolved syscalls
            u32 a = addr;
            do { a-=4; } while (VREAD32(a) != 0x27BD0030);
			MAKE_INSTRUCTION(a+4, 0x00001021);
            devkit_patched = 1;
        }
    }

    loadcore_text = text_addr;
    flushCache();
}

// Common rebootex patches for PSP and Vita
void findBootFunctions() {
    // find functions
    for (u32 addr = REBOOT_TEXT; addr<reboot_end; addr+=4) {
        u32 data = VREAD32(addr);
        if (data == 0xBD01FFC0) { // sceBootDacheWritebackInvalidateAll
            u32 a = addr;
            do {a-=4;} while (VREAD32(a) != 0x40088000);
            sceBootDacheWritebackInvalidateAll = (void*)a;

		} else if (data == 0xBD14FFC0) { // sceBootIcacheInvalidateAll
            u32 a = addr;
            do {a-=4;} while (VREAD32(a) != 0x40088000);
            sceBootIcacheInvalidateAll = (void*)a;

		} else if (strcmp("ApplyPspRelSection", (char*)addr) == 0 || strcmp("StopBoot", (char*)addr) == 0) {
            reboot_end = (addr & -0x4); // found end of reboot buffer
            break;

		} else {
            if (ble_config->boot_type == TYPE_REBOOTEX) {
                if (data == 0x8FA50008 && VREAD32(addr+8) == 0x8FA40004) { // UnpackBootConfig
                    UnpackBootConfigArg = addr+8;
                    u32 a = addr;
                    do { a+=4; } while (VREAD32(a) != 0x24060001);
                    UnpackBootConfig = (void*)K_EXTRACT_CALL(a-4);
                    UnpackBootConfigCall = a-4;
                }

			} else if (ble_config->boot_type == TYPE_PAYLOADEX) {
                if (data == 0x8FA40004) { // UnpackBootConfig
                    if (VREAD32(addr+8) == 0x8FA50008) {
                        UnpackBootConfigArg = addr;
                        UnpackBootConfig = (void*)K_EXTRACT_CALL(addr+4);
                        UnpackBootConfigCall = addr+4;

					} else if (VREAD32(addr+4) == 0x8FA50008) {
                        UnpackBootConfigArg = addr;
                        UnpackBootConfig = (void*)K_EXTRACT_CALL(addr+8);
                        UnpackBootConfigCall = addr+8;
                    }
                }
            }
        }
    }
    flushCache();
}

void configureBoot(BootLoadExConfig* config) {
    ble_config = config;
}
