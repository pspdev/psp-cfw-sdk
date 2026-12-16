#ifndef _BOOTLOADEX_H_
#define _BOOTLOADEX_H_

#include <pspsdk.h>

#include <cfwmacros.h>
#include <psppayloadex.h>
#include <psprebootex.h>

typedef enum {
    FLASH_BOOT,
    MS_BOOT
} BootStorage;

typedef enum {
    TYPE_REBOOTEX,
    TYPE_PAYLOADEX
} BootType;

typedef struct {
    char *name;
    void *buffer;
    u32 size;
} BootFile;

// Sony flash0 files
typedef struct {
    int nfiles;
    char bootfile[100][64]; // list of boot files
} BootFileList;
#define BOOT_FILE_LIST_ADDR 0x08800100

typedef struct{
    u8 filesize[4];
    char namelen;
    char name[1];
} ExtraFlashFile;

// Vita Buffered RAM flash0 Filesystem Structure
typedef struct VitaFlashBufferFile
{
    char * name;
    void * content;
    unsigned int size;
} VitaFlashBufferFile;

struct BtcnfModuleAdd {
    char *prxname;
    char *insertbefore;
    u32 flags;
};

struct BtcnfModuleDel {
    char *prxname;
    u32 flags;
};

typedef struct {
    BootType boot_type;
    BootStorage boot_storage;
    union { // IO operations
        struct {
            u8 use_fatms371; // enable/disable fatms371 mod support
            s8 use_dc; // 0 = auto, <0 = disable, >0 = enable
            s8 use_tm; // <0 = disable, >=0 = enable
            u8 unused; // for future use
            char* tm_path;
            int (*FatMount)();
            int (*FatOpen)(const char*);
            int (*FatRead)(void*, u32);
            int (*FatClose)();
            void (*BtcnfPathHandler)(char* path);
        } psp_io;
        struct {
            int redirect_flash;
            int (*pspemuLfatOpenExtra)(BootFile*);
        } vita_io;
    } extra_io;
    struct { // runtime module, gets injected into boot sequence during reboot
        char *before;
        void *buffer;
        u32 size;
        u32 flags;
    } rtm_mod;
    int (*extraPRXDecrypt)(void *, unsigned int, unsigned int *);
    int (*extraCheckExecFile)(unsigned char *, void *);
    int (*UnpackBootConfig)(char*, int);
    void** seed_key;
} BootLoadExConfig;


#define OE_TAG_PRO 0xC01DB15D
#define OE_TAG_LME 0xC6BA41D3

// fatms371
#define PATH_FATMS_HELPER FLASH0_PATH "kd/_fatmshlp.prx"
#define PATH_FATMS_371 FLASH0_PATH "kd/_fatms371.prx"

#define VITA_FLASH_EXTRA 0x8BA00000 // extra flash ramfs on vita
#define MAX_FLASH0_SIZE 0x50000 // max size of FLASH0 package

extern int psp_model;
extern u32 reboot_end;
extern u32 loadcore_text;
extern BootLoadExConfig* ble_config;
extern BootFileList* boot_files;

// rtm module io flag
extern int rebootmodule_open;

// sceBoot Main Function
extern int (* sceBoot)(int, int, int, int, int, int, int);

// Cache functions
extern void (* sceBootIcacheInvalidateAll)(void);
extern void (* sceBootDacheWritebackInvalidateAll)(void);

// PRX Decrypter Function
extern int (* origPRXDecrypt)(void *, unsigned int, unsigned int *);
extern int (* origCheckExecFile)(unsigned char * addr, void * arg2);
void unPatchLoadCorePRXDecrypt();
void unPatchLoadCoreCheckExec();

// UnpackBootConfig
extern int (* UnpackBootConfig)(char * buffer, int length);
extern u32 UnpackBootConfigCall;
extern u32 UnpackBootConfigArg;

// available seed keys
extern void* seed_key_660tt[];
extern void* seed_key_502tt[];
extern void* seed_key_555tt[];
extern void* seed_key_639[];
extern void* seed_key_620[];
extern void* seed_key_570[];
extern void* seed_key_550[];
extern void* seed_key_500[];
extern void* seed_key_421[];
extern void* seed_key_420[];
extern void* seed_key_401[];
extern void* seed_key_340[];
extern void* seed_key_310[];
extern void* seed_key_271[];

// pspbtcnf functions
int SearchPrx(char *buffer, const char *modname);
int AddPRXNoCopyName(char * buffer, const char * insertbefore, int prxname_offset, u32 flags);
int AddPRX(char * buffer, const char * insertbefore, const char * prxname, u32 flags);
int RemovePrx(char *buffer, const char *prxname, u32 flags);
int MovePrx(char * buffer, const char * insertbefore, const char * prxname, u32 flags);
int ModifyPrxFlag(char *buffer, const char* modname, u32 flags);
int GetPrxFlag(char *buffer, const char* modname, u32 *flags);

// Scanner functions
u32 FindImportRange(char *libname, u32 nid, u32 lower, u32 higher);

// BootLoadEx functions
void configureBoot(BootLoadExConfig*);
void findBootFunctions();
void patchLoadCore(u32 entry);
void patchRebootBuffer();
void xor_cipher(u8* data, u32 size, u8* key, u32 key_size);

// PSP IO functions
extern int (* sceBootLfatOpen)(const char * filename);
extern int (* sceBootLfatRead)(char * buffer, int length);
extern int (* sceBootLfatClose)(void);

// PSP specific functions
void patchBootPSP();
int file_exists(const char *path);
int is_fatms371(void);
int patch_bootconf_fatms371(char *buffer, int length);
int patch_bootconf_timemachine(char *buffer, int length);

// Vita specific functions
void patchBootVita();
int vitaFlashOpenExtra(BootFile* file, const char* path);
void vitaFlashRelocateFile(BootFile* file);

void flushCache();

#endif
