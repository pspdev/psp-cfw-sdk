#ifndef BOOTLOADEX_M33_H
#define BOOTLOADEX_M33_H

extern u8 g_recovery_mode;

void BtcnfPathHandlerM33(char* path);
int UnpackBootConfigM33(char *buffer, int length);

#endif