#ifndef _PAYLOADEX_H_
#define _PAYLOADEX_H_

#define LOADER_TEXT (0x040EC000) // cIPL load address
#define MAINBIN_TEXT (0x04000000) // IPL load address

// Syscon mem address used for TimeMachine resume support
#define SYSCON_SCRATCHPAD_RESUME_FW_ADDR 0x4
#define SYSCON_SCRATCHPAD_RESUME_CFW_ADDR 0x8

#endif