#include <string.h>

#include <cfwmacros.h>
#include <pspheaders.h>
#include <pspbtcnf.h>
#include <rebootexconfig.h>
#include <systemctrl.h>
#include <systemctrl_se.h>

#include "bootloadex.h"
#include "bootloadex_m33.h"

u8 g_recovery_mode = 0;

void BtcnfPathHandlerM33(char* path){
    char* suffix = "_umd.bin";
    if (ble_config->boot_type == TYPE_REBOOTEX){
        RebootexConfigM33 *rebootex_param = (void *)REBOOTEX_CONFIG;
        switch (rebootex_param->iso_mode){
            case BOOT_MODE_MARCH33:
                suffix = "_m33.bin";
                break;
            case BOOT_MODE_NP9660:
                suffix = "_np.bin";
                break;
            case BOOT_MODE_RECOVERY:
                suffix = "_recovery.bin";
                break;
            case BOOT_MODE_NORMAL:
            default: break;
        }
    }
    if (g_recovery_mode) suffix = "_recovery.bin";
    memcpy(&path[strlen(path) - 4], suffix, strlen(suffix) + 1);
}

int UnpackBootConfigM33(char *buffer, int length){
    return length;
}

int M33PRXDecrypt(void* buf, unsigned int size, unsigned int * newsize){
    unPatchLoadCorePRXDecrypt();
    unPatchLoadCoreCheckExec();
    flushCache();
    return 0;
}