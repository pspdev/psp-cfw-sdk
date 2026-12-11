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

#ifndef _REBOOTCONFIG_H_
#define _REBOOTCONFIG_H_

#include <pspsdk.h>
#include <systemctrl_se.h>

#define REBOOTEX_MAX_SIZE 0x5000

// Reboot Buffer Configuration Address
#define REBOOTEX_CONFIG 0x88FB0000

// PROCFW Reboot Buffer ISO Path Address
#define REBOOTEX_CONFIG_ISO_PATH 0x88FB0100

// PROCFW/ARK Reboot Buffer ISO Path (so we don't lose that information)
#define REBOOTEX_CONFIG_ISO_PATH_MAXSIZE 0x100

// L/ME
#define REBOOTEX_FILELEN_MAX_LME 0x50
#define REBOOTEX_FILELEN_MAX_M33 0x50

// PROCFW Reboot Configuration Magic
#define REBOOTEX_CONFIG_MAGIC_PRO 0xC01DB15D

/**
    Originally ARK used a similar rebootex config as PRO with the same magic number.
    Yet it wasn't fully binary compatible with PRO's rebootex config.
    Now we are using a different magic number to identify ARK's rebootconfig vs PRO's.
    This allows ARK SystemControl to work with PRO's reboot buffer configuration.

    If ARK can't detect rebootex configuration, several CFW functions that work with it will be disabled
        (such as being able to change ISO driver, ISO path, reboot module and such).
*/

// ARK Rebootex config
typedef struct RebootexConfigARK {
    unsigned int magic; // ARK magic
    unsigned int reboot_buffer_size; // size of this struct (redundancy)
    unsigned char iso_mode; // Inferno, NP9660
    unsigned char iso_disc_type; // mounted ISO disc type (GAME/VIDEO/AUDIO)
    char iso_path[REBOOTEX_CONFIG_ISO_PATH_MAXSIZE]; // inferno ISO path
    struct { // runtime module, gets injected into boot sequence during reboot
        char *before;
        void *buffer;
        u32 size;
        u32 flags;
    } rtm_mod;
    char game_id[10]; // GameID of currently running game
    unsigned int boot_from_fw_version; // for TimeMachine
    int fake_apitype; // for pspemu ef0 support
    struct { // information about last played
        int apitype;
        char game_id[10];
        char path[REBOOTEX_CONFIG_ISO_PATH_MAXSIZE];
    } last_played;
} RebootexConfigARK;

typedef struct RebootexConfigTNCEF {
    /** The boot mode. One of `BootModes`. */
    int bootfileindex;
    /** Custom set of the Disc Type of the ISO to use on reboot. Bit or'ed of `pspUmdTypes`. */
    u8 iso_disc_type;

    /** The module that will go after the custom module to load. */
    char *module_after;
    /** The custom module module to be added before `module_after`. */
    void *buf;
    /** The size of the custom module in `buf`. */
    int size;
    /** The module flags for the custom module in `buf`. */
    int flags;

    /** The size of the partition 2 of the RAM. */
    u32 ram2;
    /** The size of the partition 11 of the RAM. */
    u32 ram11;

    /** The ISO filename to be used on reboot. */
    char umdfilename[256];
    /** The ISO title ID of the last launched title. */
    char title_id[10];
} RebootexConfigTNCEF;
typedef RebootexConfigTNCEF RebootexConfigADR;
typedef RebootexConfigTNCEF RebootexConfigEPI;

/** Legacy M33-3.90 release, here more for knowledge preservation. */
typedef struct RebootexConfigM33_390 {
    char    iso_filename[REBOOTEX_FILELEN_MAX_M33];
    u8 config[112];
    int     iso_mode;
    int     ram2;
    int     ram9;
    int     booted150;
} RebootexConfigM33_390;

typedef struct RebootexConfigM33 {
    char    iso_filename[REBOOTEX_FILELEN_MAX_M33];
    u8      config[112]; /* Legacy handoff excludes bootconffileindex. */
    int     iso_mode;
    int     ram2;
    int     ram9;
    int     booted150;
} RebootexConfigM33;

// L/ME
typedef struct RebootexConfigLME {
    char    file[REBOOTEX_FILELEN_MAX_LME];//0
    u8      config[152];//0x50
    int     reboot_index;//0xc0
    int     mem2;
    int     mem9;
    int     k150_flag;
    void*   on_reboot_after;
    void*   on_reboot_buf;
    int     on_reboot_size;
    int     on_reboot_flag;
} RebootexConfigLME;

typedef struct RebootexConfigPRO {
    u32 magic;
    u32 rebootex_size;
    u32 p2_size;
    u32 p9_size;
    char *insert_module_before;
    void *insert_module_binary;
    u32 insert_module_size;
    u32 insert_module_flags;
    u32 psp_fw_version;
    u8 psp_model;
    u8 iso_mode;
    u8 recovery_mode;
    u8 ofw_mode;
    u8 iso_disc_type;
} RebootexConfigPRO;

typedef union {
    RebootexConfigM33 m33;
    RebootexConfigLME lme;
    RebootexConfigPRO pro;
    RebootexConfigARK ark;
    RebootexConfigEPI adr;
} RebootexConfig;


#endif

