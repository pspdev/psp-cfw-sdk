#ifndef SYSTEMCTRL_M33_H
#define SYSTEMCTRL_M33_H

#include <bootinfo.h>

typedef struct InitControl
{
	u32 text_addr;
	BootInfo *bootinfo;
	int  *apitype;
	char **filename;
	int  *mode;
	int  *powerlock_count;
	int (* FreeUnkParamAndModuleInfo)(BootInfo *);
	int (* FreeParamsAndBootInfo)(BootInfo *);
	int (* ProcessCallbacks)(int n);
} InitControl;

InitControl *sctrlHENGetInitControl();
void sctrlHENTakeInitControl(int (* ictrl)(InitControl *));

#endif