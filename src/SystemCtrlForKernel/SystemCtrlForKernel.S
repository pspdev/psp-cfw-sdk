	.set noreorder

#include "pspimport.s"

// Build files
// SystemCtrlForKernel_XXXX.o

#ifdef F_SystemCtrlForKernel_0000
	IMPORT_START "SystemCtrlForKernel",0x00090000
#endif
#ifdef F_SystemCtrlForKernel_0001
	IMPORT_FUNC  "SystemCtrlForKernel",0x2D10FB28,sctrlKernelLoadExecVSHWithApitype
#endif
#ifdef F_SystemCtrlForKernel_0002
	IMPORT_FUNC  "SystemCtrlForKernel",0xEB74FE45,sctrlKernelSetUserLevel
#endif
#ifdef F_SystemCtrlForKernel_0003
	IMPORT_FUNC  "SystemCtrlForKernel",0xD8FF9B99,sctrlKernelSetDevkitVersion
#endif
#ifdef F_SystemCtrlForKernel_0004
	IMPORT_FUNC  "SystemCtrlForKernel",0x1090A2E1,sctrlHENGetVersion
#endif
#ifdef F_SystemCtrlForKernel_0005
	IMPORT_FUNC  "SystemCtrlForKernel",0x5328B431,sctrlHENGetMinorVersion
#endif
#ifdef F_SystemCtrlForKernel_0006
	IMPORT_FUNC  "SystemCtrlForKernel",0x78E46415,sctrlHENFindDriver
#endif
#ifdef F_SystemCtrlForKernel_0007
	IMPORT_FUNC  "SystemCtrlForKernel",0x159AF5CC,sctrlHENFindFunction
#endif
#ifdef F_SystemCtrlForKernel_0008
	IMPORT_FUNC  "SystemCtrlForKernel",0xF988C1DC,sctrlHENPatchSyscall
#endif
#ifdef F_SystemCtrlForKernel_0009
	IMPORT_FUNC_WITH_ALIAS  "SystemCtrlForKernel",0x826668E9,sctrlHENPatchSyscall,PatchSyscall
#endif
#ifdef F_SystemCtrlForKernel_0010
	IMPORT_FUNC  "SystemCtrlForKernel",0x02BFCB5F,sctrlHENPatchSyscall
#endif
#ifdef F_SystemCtrlForKernel_0011
	IMPORT_FUNC  "SystemCtrlForKernel",0x1C90BECB,sctrlHENSetStartModuleHandler
#endif
#ifdef F_SystemCtrlForKernel_0012
	IMPORT_FUNC  "SystemCtrlForKernel",0xCE0A654E,sctrlHENLoadModuleOnReboot
#endif
#ifdef F_SystemCtrlForKernel_0013
	IMPORT_FUNC_WITH_ALIAS  "SystemCtrlForKernel",0xF9584CAD,oe_malloc,sctrlKernelMalloc
#endif
#ifdef F_SystemCtrlForKernel_0014
	IMPORT_FUNC_WITH_ALIAS  "SystemCtrlForKernel",0xA65E8BC4,oe_free,sctrlKernelFree
#endif
#ifdef F_SystemCtrlForKernel_0015
    IMPORT_FUNC "SystemCtrlForKernel",0x18B687A6,sctrlHENGetRebootexConfig
#endif
#ifdef F_SystemCtrlForKernel_0016
	IMPORT_FUNC "SystemCtrlForKernel",0x646FE67F,sctrlHENSetLoadRebootOverrideHandler
#endif
#ifdef F_SystemCtrlForKernel_0017
	IMPORT_FUNC  "SystemCtrlForKernel",0xBA21998E,sctrlSEGetUmdFile
#endif
#ifdef F_SystemCtrlForKernel_0018
	IMPORT_FUNC  "SystemCtrlForKernel",0xAC56B90B,GetUmdFile
#endif
#ifdef F_SystemCtrlForKernel_0019
	IMPORT_FUNC  "SystemCtrlForKernel",0x5A35C948,sctrlSESetUmdFile
#endif
#ifdef F_SystemCtrlForKernel_0020
	IMPORT_FUNC_WITH_ALIAS  "SystemCtrlForKernel",0xB64186D0,SetUmdFile,sctrlSESetUmdFile
#endif
#ifdef F_SystemCtrlForKernel_0021
	IMPORT_FUNC  "SystemCtrlForKernel",0x8D5BE1F0,sctrlKernelSetInitApitype
#endif
#ifdef F_SystemCtrlForKernel_0022
	IMPORT_FUNC  "SystemCtrlForKernel",0x128112C3,sctrlKernelSetInitFileName
#endif
#ifdef F_SystemCtrlForKernel_0023
	IMPORT_FUNC  "SystemCtrlForKernel",0x62CAC4CF,sctrlPatchModule
#endif
#ifdef F_SystemCtrlForKernel_0024
	IMPORT_FUNC  "SystemCtrlForKernel",0x2A868045,sctrlModuleTextAddr
#endif
#ifdef F_SystemCtrlForKernel_0025
	IMPORT_FUNC  "SystemCtrlForKernel",0x557F0B8C,sctrlGetInitTextAddr
#endif
#ifdef F_SystemCtrlForKernel_0026
	IMPORT_FUNC  "SystemCtrlForKernel",0x72F29A6E,sctrlGetInitTextAddr
#endif
#ifdef F_SystemCtrlForKernel_0027
	IMPORT_FUNC  "SystemCtrlForKernel",0x259B51CE,sctrlSetCustomStartModule
#endif
#ifdef F_SystemCtrlForKernel_0028
	IMPORT_FUNC  "SystemCtrlForKernel",0x603EE1D0,sctrlKernelSetNidResolver
#endif
#ifdef F_SystemCtrlForKernel_0029
	IMPORT_FUNC  "SystemCtrlForKernel",0xB364FBB4,sctrlKernelRand
#endif
#ifdef F_SystemCtrlForKernel_0030
	IMPORT_FUNC_WITH_ALIAS  "SystemCtrlForKernel",0xFAC22931,sctrlFindImportLib,sctrlHENFindImportLib
#endif
#ifdef F_SystemCtrlForKernel_0031
	IMPORT_FUNC  "SystemCtrlForKernel",0x9EFDE773,sctrlFindImportByNID
#endif
#ifdef F_SystemCtrlForKernel_0032
	IMPORT_FUNC  "SystemCtrlForKernel",0x72F47790,sctrlHookImportByNID
#endif
#ifdef F_SystemCtrlForKernel_0033
	IMPORT_FUNC  "SystemCtrlForKernel",0x17691875,sctrlFlushCache
#endif
#ifdef F_SystemCtrlForKernel_0034
	IMPORT_FUNC  "SystemCtrlForKernel",0xCC9ADCF8,sctrlHENSetSpeed
#endif
#ifdef F_SystemCtrlForKernel_0035
	IMPORT_FUNC  "SystemCtrlForKernel",0xBC939DC1,sctrlSESetBootConfFileIndex
#endif
#ifdef F_SystemCtrlForKernel_0036
	IMPORT_FUNC  "SystemCtrlForKernel",0x70B92B45,sctrlSEGetBootConfFileIndex
#endif
#ifdef F_SystemCtrlForKernel_0037
	IMPORT_FUNC  "SystemCtrlForKernel",0x5CB025F0,sctrlSESetBootConfFileIndex
#endif
#ifdef F_SystemCtrlForKernel_0038
	IMPORT_FUNC  "SystemCtrlForKernel",0x31C6160D,sctrlSESetDiscType
#endif
#ifdef F_SystemCtrlForKernel_0039
	IMPORT_FUNC  "SystemCtrlForKernel",0xABEF849B,sctrlSEGetDiscType
#endif
#ifdef F_SystemCtrlForKernel_0040
	IMPORT_FUNC  "SystemCtrlForKernel",0x2BA770CD,sctrlKernelSetUMDEmuFile
#endif
#ifdef F_SystemCtrlForKernel_0041
	IMPORT_FUNC  "SystemCtrlForKernel",0x56CEAF00,sctrlKernelQuerySystemCall
#endif
#ifdef F_SystemCtrlForKernel_0042
	IMPORT_FUNC  "SystemCtrlForKernel",0x76C382FF,lzo1x_decompress
#endif
#ifdef F_SystemCtrlForKernel_0043
	IMPORT_FUNC  "SystemCtrlForKernel",0xAD9849FE,sctrlKernelMsIsEf
#endif
#ifdef F_SystemCtrlForKernel_0044
	IMPORT_FUNC  "SystemCtrlForKernel",0x0796385F,sctrlGetSfoPARAM
#endif
#ifdef F_SystemCtrlForKernel_0045
	IMPORT_FUNC  "SystemCtrlForKernel",0xFCE44FB8,sctrlGetInitPARAM
#endif
#ifdef F_SystemCtrlForKernel_0046
	IMPORT_FUNC  "SystemCtrlForKernel",0x39DF1C8B,sctrlHENFindImport
#endif
#ifdef F_SystemCtrlForKernel_0047
	IMPORT_FUNC  "SystemCtrlForKernel",0xC4D88D50,sctrlHENIsSystemBooted
#endif
#ifdef F_SystemCtrlForKernel_0048
	IMPORT_FUNC  "SystemCtrlForKernel",0x16100529,LZ4_decompress_fast
#endif
#ifdef F_SystemCtrlForKernel_0049
	IMPORT_FUNC  "SystemCtrlForKernel",0x2794CCF4,sctrlKernelExitVSH
#endif
#ifdef F_SystemCtrlForKernel_0050
	IMPORT_FUNC  "SystemCtrlForKernel",0xAD4D5EA5,sctrlSESetConfigEx
#endif
#ifdef F_SystemCtrlForKernel_0051
	IMPORT_FUNC  "SystemCtrlForKernel",0x8E426F09,sctrlSEGetConfigEx
#endif
#ifdef F_SystemCtrlForKernel_0052
	IMPORT_FUNC  "SystemCtrlForKernel",0x1DDDAD0C,sctrlSESetConfig
#endif
#ifdef F_SystemCtrlForKernel_0053
	IMPORT_FUNC  "SystemCtrlForKernel",0x16C3B7EE,sctrlSEGetConfig
#endif
#ifdef F_SystemCtrlForKernel_0054
    IMPORT_FUNC "SystemCtrlForKernel",0x162DC9FC,sctrlExitToLauncher
#endif
#ifdef F_SystemCtrlForKernel_0055
    IMPORT_FUNC "SystemCtrlForKernel",0xD339E2E9,sctrlHENIsSE
#endif
#ifdef F_SystemCtrlForKernel_0056
    IMPORT_FUNC "SystemCtrlForKernel",0x2E2935EF,sctrlHENIsDevhook
#endif
#ifdef F_SystemCtrlForKernel_0057
    IMPORT_FUNC "SystemCtrlForKernel",0x287C1E4F,sctrlPatchExitGame
#endif
#ifdef F_SystemCtrlForKernel_0058
    IMPORT_FUNC "SystemCtrlForKernel",0x79553CCE,sctrlExitGameMenu
#endif
#ifdef F_SystemCtrlForKernel_0059
    IMPORT_FUNC "SystemCtrlForKernel",0x99C088A5,sctrlExitToRecovery
#endif
#ifdef F_SystemCtrlForKernel_0060
	IMPORT_FUNC "SystemCtrlForKernel",0x221400A6,sctrlSetStartModuleExtra
#endif
#ifdef F_SystemCtrlForKernel_0061
	IMPORT_FUNC "SystemCtrlForKernel",0xDCDC3891,sctrlHENSetRebootexOverride
#endif
#ifdef F_SystemCtrlForKernel_0062
	IMPORT_FUNC "SystemCtrlForKernel",0x08C785BE,sctrlHENSetRebootexConfigOverride
#endif
#ifdef F_SystemCtrlForKernel_0063
    IMPORT_FUNC "SystemCtrlForKernel",0x577AF198,sctrlKernelLoadExecVSHDisc
#endif
#ifdef F_SystemCtrlForKernel_0064
    IMPORT_FUNC "SystemCtrlForKernel",0x94FE5E4B,sctrlKernelLoadExecVSHDiscUpdater
#endif
#ifdef F_SystemCtrlForKernel_0065
    IMPORT_FUNC "SystemCtrlForKernel",0x75643FCA,sctrlKernelLoadExecVSHMs1
#endif
#ifdef F_SystemCtrlForKernel_0066
    IMPORT_FUNC "SystemCtrlForKernel",0xABA7F1B0,sctrlKernelLoadExecVSHMs2
#endif
#ifdef F_SystemCtrlForKernel_0067
    IMPORT_FUNC "SystemCtrlForKernel",0x7B369596,sctrlKernelLoadExecVSHMs3
#endif
#ifdef F_SystemCtrlForKernel_0068
    IMPORT_FUNC "SystemCtrlForKernel",0xD690750F,sctrlKernelLoadExecVSHMs4
#endif
#ifdef F_SystemCtrlForKernel_0069
    IMPORT_FUNC "SystemCtrlForKernel",0xAF22D576,sctrlKernelLoadExecVSHEf2
#endif
#ifdef F_SystemCtrlForKernel_0070
    IMPORT_FUNC "SystemCtrlForKernel",0xB47C9D77,sctrlSEGetVersion
#endif
#ifdef F_SystemCtrlForKernel_0071
    IMPORT_FUNC "SystemCtrlForKernel",0xE6B0F656,sctrlHENFindImport
#endif
#ifdef F_SystemCtrlForKernel_0072
    IMPORT_FUNC "SystemCtrlForKernel",0xBBF21F64,sctrlSEGetUmdFileEx
#endif
#ifdef F_SystemCtrlForKernel_0073
    IMPORT_FUNC "SystemCtrlForKernel",0xCF817542,sctrlSESetUmdFileEx
#endif
#ifdef F_SystemCtrlForKernel_0074
    IMPORT_FUNC_WITH_ALIAS "SystemCtrlForKernel",0xCB76B778,sctrlKernelSetInitKeyConfig, sctrlKernelSetApplicationType
#endif
#ifdef F_SystemCtrlForKernel_0075
    IMPORT_FUNC "SystemCtrlForKernel",0x32677DD3,sctrlKernelResolveNid
#endif
#ifdef F_SystemCtrlForKernel_0076
    IMPORT_FUNC "SystemCtrlForKernel",0x745286D1,sctrlHENSetMemory
#endif
#ifdef F_SystemCtrlForKernel_0077
    IMPORT_FUNC "SystemCtrlForKernel",0x8B2D99E4,sctrlHENApplyMemory
#endif
#ifdef F_SystemCtrlForKernel_0078
    IMPORT_FUNC "SystemCtrlForKernel",0x2F157BAF,sctrlSEApplyConfig
#endif
#ifdef F_SystemCtrlForKernel_0079
    IMPORT_FUNC "SystemCtrlForKernel",0x07232EA5,sctrlHENRegisterHomebrewLoader
#endif
#ifdef F_SystemCtrlForKernel_0080
    IMPORT_FUNC "SystemCtrlForKernel",0xAC0E84D1,sctrlHENRegisterKDecryptHandler
#endif
#ifdef F_SystemCtrlForKernel_0081
    IMPORT_FUNC "SystemCtrlForKernel",0x1F3037FB,sctrlHENRegisterMDecryptHandler
#endif
#ifdef F_SystemCtrlForKernel_0082
    IMPORT_FUNC "SystemCtrlForKernel",0x053FAC1D,sctrlKernelBootFrom
#endif
#ifdef F_SystemCtrlForKernel_0083
    IMPORT_FUNC "SystemCtrlForKernel",0x85B520C6,sctrlSEMountUmdFromFile
#endif
#ifdef F_SystemCtrlForKernel_0084
    IMPORT_FUNC "SystemCtrlForKernel",0x512E0CD8,sctrlSEUmountUmd
#endif
#ifdef F_SystemCtrlForKernel_0085
    IMPORT_FUNC "SystemCtrlForKernel",0xFFEFA034,sctrlSESetDiscOut
#endif
#ifdef F_SystemCtrlForKernel_0086
    IMPORT_FUNC "SystemCtrlForKernel",0x22A45DB7,sctrlHENIsToolKit
#endif
#ifdef F_SystemCtrlForKernel_0087
    IMPORT_FUNC "SystemCtrlForKernel",0x6A5F76B5,sctrlHENRegisterLLEHandler
#endif
#ifdef F_SystemCtrlForKernel_0088
    IMPORT_FUNC "SystemCtrlForKernel",0x23833651,sctrlGetThreadUIDByName
#endif
#ifdef F_SystemCtrlForKernel_0089
    IMPORT_FUNC "SystemCtrlForKernel",0xDB39A3EC,sctrlHENHijackFunction
#endif
#ifdef F_SystemCtrlForKernel_0090
    IMPORT_FUNC "SystemCtrlForKernel",0xC68F9EF8,sctrlHENFindJALGeneric
#endif
#ifdef F_SystemCtrlForKernel_0091
    IMPORT_FUNC "SystemCtrlForKernel",0x2F46829B,sctrlHENFindFirstBEQ
#endif
#ifdef F_SystemCtrlForKernel_0092
    IMPORT_FUNC "SystemCtrlForKernel",0x6F515CDC,sctrlHENFindRefInGlobals
#endif
#ifdef F_SystemCtrlForKernel_0093
    IMPORT_FUNC "SystemCtrlForKernel",0x46268461,sctrlHENFindFunctionInMod
#endif
#ifdef F_SystemCtrlForKernel_0094
    IMPORT_FUNC "SystemCtrlForKernel",0xDF306CFC,sctrlHENFindImportInMod
#endif
#ifdef F_SystemCtrlForKernel_0095
    IMPORT_FUNC "SystemCtrlForKernel",0xD67E7551,sctrlSEGetConfigInternal
#endif
#ifdef F_SystemCtrlForKernel_0096
    IMPORT_FUNC "SystemCtrlForKernel",0x2A199EFE,oe_memalign
#endif
#ifdef F_SystemCtrlForKernel_0097
    IMPORT_FUNC "SystemCtrlForKernel",0x7F5FBFCC,sctrlHENMakeSyscallStub
#endif
#ifdef F_SystemCtrlForKernel_0098
    IMPORT_FUNC "SystemCtrlForKernel",0xE5ACCCD1,sctrlMsCacheInit
#endif
#ifdef F_SystemCtrlForKernel_0099
    IMPORT_FUNC "SystemCtrlForKernel",0x8C8606FD,sctrlIsLoadingPlugins
#endif
#ifdef F_SystemCtrlForKernel_0100
    IMPORT_FUNC "SystemCtrlForKernel",0xD888F867,sctrlGetMemoryPartition
#endif
#ifdef F_SystemCtrlForKernel_0101
    IMPORT_FUNC "SystemCtrlForKernel",0xFD6E46EC,sctrlHENGetSpeed
#endif
#ifdef F_SystemCtrlForKernel_0102
    IMPORT_FUNC "SystemCtrlForKernel",0xE8A11ABE,sctrlHENSetSystemBootedHandler
#endif
#ifdef F_SystemCtrlForKernel_0103
    IMPORT_FUNC "SystemCtrlForKernel",0x32414F2A,sctrlSERstConfig
#endif
#ifdef F_SystemCtrlForKernel_0104
    IMPORT_FUNC "SystemCtrlForKernel",0x649D290E,sctrlSERstConfigEx
#endif
#ifdef F_SystemCtrlForKernel_0105
    IMPORT_FUNC "SystemCtrlForKernel",0x260CA420,isofs_init
#endif
#ifdef F_SystemCtrlForKernel_0106
    IMPORT_FUNC "SystemCtrlForKernel",0xB078D9A0,isofs_exit
#endif
#ifdef F_SystemCtrlForKernel_0107
    IMPORT_FUNC "SystemCtrlForKernel",0xE82E932B,isofs_open
#endif
#ifdef F_SystemCtrlForKernel_0108
    IMPORT_FUNC "SystemCtrlForKernel",0x324FB7B1,isofs_read
#endif
#ifdef F_SystemCtrlForKernel_0109
    IMPORT_FUNC "SystemCtrlForKernel",0xCAE6A8E1,isofs_close
#endif
#ifdef F_SystemCtrlForKernel_0110
    IMPORT_FUNC "SystemCtrlForKernel",0x3BC8E648,isofs_lseek
#endif
#ifdef F_SystemCtrlForKernel_0111
    IMPORT_FUNC "SystemCtrlForKernel",0xDC974FF8,isofs_getstat
#endif
#ifdef F_SystemCtrlForKernel_0112
    IMPORT_FUNC "SystemCtrlForKernel",0x7E6F2BBA,isofs_fastinit
#endif
#ifdef F_SystemCtrlForKernel_0113
    IMPORT_FUNC "SystemCtrlForKernel",0x22A45DB7,sctrlHENIsTestingTool
#endif
#ifdef F_SystemCtrlForKernel_0114
    IMPORT_FUNC "SystemCtrlForKernel",0x98012538,SetSpeed
#endif
