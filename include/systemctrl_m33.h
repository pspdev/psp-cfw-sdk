#ifndef __SYSTEMCTRL_M33_H__
#define __SYSTEMCTRL_M33_H__

#include <psptypes.h>
#include <bootinfo.h>

typedef struct InitControl {
    u32 text_addr;
    BootInfo *bootinfo;
    int *apitype;
    char **filename;
    int *mode;
    int *powerlock_count;
    int (*FreeUnkParamAndModuleInfo)(BootInfo *);
    int (*FreeParamsAndBootInfo)(BootInfo *);
    int (*ProcessCallbacks)(int n);
} InitControl;

InitControl *sctrlHENGetInitControl(void);
void sctrlHENTakeInitControl(int (*ictrl)(InitControl *));

/** Balika's extension API, not part of OG M33 */
int sctrlHENIsTestingTool(void);

#endif /* __SYSTEMCTRL_M33_H__ */