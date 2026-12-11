#ifndef _PAYLOADEX_H_
#define _PAYLOADEX_H_

#define LOADER_TEXT (0x040EC000) // cIPL load address
#define MAINBIN_TEXT (0x04000000) // IPL load address

// Syscon mem address used for TimeMachine resume support
#define SYSCON_SCRATCHPAD_RESUME_FW_ADDR 0x4
#define SYSCON_SCRATCHPAD_RESUME_CFW_ADDR 0x8

// Testing Tool firmwares share the devkit version of their retail counterpart (5.02, 5.55),
// so this flag is ORed into the saved FW version to tell them apart on resume
#define SYSCON_RESUME_FW_TESTINGTOOL_FLAG 0x80000000

#endif