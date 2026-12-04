#ifndef BOOTLOADEX_LME_H
#define BOOTLOADEX_LME_H

extern int lme_recovery_mode;

int LMEPRXDecrypt(void* prx, unsigned int size, unsigned int * newsize);

void BtcnfPathHandlerLME(char* path);
int UnpackBootConfigLMEPSP(char *buffer, int length);

#endif