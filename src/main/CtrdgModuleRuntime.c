#include "types.h"

typedef struct {
    u32 entryInstruction;
    u8 logo[0x9c];
    u8 gameTitle[12];
    u32 gameCode;
    u16 makerCode;
    u8 fixedValue;
    u8 unitCode;
    u8 deviceType;
    u8 moduleInfo[3];
    u8 reservedB8[4];
    u8 version;
    u8 headerChecksum;
    u16 moduleId;
} CtrdgAgbHeader;

typedef struct {
    u32 workerThreadStorage[0xc0 / sizeof(u32)];
    void *pendingTask;
    u32 endTask[0x24 / sizeof(u32)];
} CtrdgModuleTaskWork;

typedef struct {
    u32 moduleInfoInitStarted;
    u32 phiAcknowledgement;
    u32 initializationStarted;
    u32 pulledOutHandled;
    u32 cartridgePullOutChecks[2];
    u32 (*terminateRequestCallback)(void);
    u32 headerAlignment;
    CtrdgAgbHeader header;
    CtrdgModuleTaskWork taskWork;
} CtrdgModuleRuntimeStorage;

#define CTRDG_MODULE_OFFSET(field) ((u32)&((CtrdgModuleRuntimeStorage *)0)->field)
typedef char CtrdgAgbHeaderSize[(sizeof(CtrdgAgbHeader) == 0xc0) ? 1 : -1];
typedef char CtrdgModuleTaskWorkSize[(sizeof(CtrdgModuleTaskWork) == 0xe8) ? 1 : -1];
typedef char CtrdgModuleHeaderStart[(CTRDG_MODULE_OFFSET(header) == 0x20) ? 1 : -1];

// linker-alias: gCtrdgSetPhiCallbackClearedFlag gCtrdgModuleInfoInitStarted 0x4 .bss
// linker-alias: gCtrdgInitStarted gCtrdgModuleInfoInitStarted 0x8 .bss
// linker-alias: gCtrdgPulledOutCallbackProcessed gCtrdgModuleInfoInitStarted 0xc .bss
// linker-alias: gCtrdgPulledOutCallbackProcessedUnreferencedStorage gCtrdgModuleInfoInitStarted 0x10 .bss
// linker-alias: gCtrdgUserPulledOutCallback gCtrdgModuleInfoInitStarted 0x18 .bss
// linker-alias: gCtrdgUserPulledOutCallbackUnreferencedStorage gCtrdgModuleInfoInitStarted 0x1c .bss
// linker-alias: gCtrdgHeaderBuffer gCtrdgModuleInfoInitStarted 0x20 .bss
// linker-alias: gCtrdgHeaderNintendoLogo gCtrdgModuleInfoInitStarted 0x24 .bss
// linker-alias: gCtrdgTaskThreadWork gCtrdgModuleInfoInitStarted 0xe0 .bss
__declspec(align(32)) CtrdgModuleRuntimeStorage gCtrdgModuleInfoInitStarted;


extern u8 gCtrdgTaskThreadWork[];
extern void CTRDGi_InitCommon(void);
extern void PXI_Init(void);
extern s32 PXI_IsCallbackReady(u32, u32);
extern void PXI_SetFifoRecvCallback(u32, void *);
extern void CTRDGi_InitModuleInfo(void);
extern void CTRDGi_CallbackForInitModuleInfo(u32, u32);
extern void CTRDGi_PulledOutCallback(u32, u32);
extern void CTRDGi_CallbackForSetPhi(void);
extern void CTRDGi_InitTaskThread(void *);
extern void CTRDG_Enable(u32);
void CTRDG_Init(void) {
    if (gCtrdgModuleInfoInitStarted.initializationStarted != 0) return;
    gCtrdgModuleInfoInitStarted.initializationStarted = 1;
    CTRDGi_InitCommon();
    gCtrdgModuleInfoInitStarted.pulledOutHandled = 0;
    PXI_Init();
    while (PXI_IsCallbackReady(0xd, 1) == 0) {
    }
    PXI_SetFifoRecvCallback(0xd, (void *)CTRDGi_CallbackForInitModuleInfo);
    CTRDGi_InitModuleInfo();
    PXI_SetFifoRecvCallback(0xd, 0);
    PXI_SetFifoRecvCallback(0xd, (void *)CTRDGi_PulledOutCallback);
    gCtrdgModuleInfoInitStarted.terminateRequestCallback = 0;
    CTRDGi_InitTaskThread(gCtrdgTaskThreadWork);
    PXI_SetFifoRecvCallback(0x11, (void *)CTRDGi_CallbackForSetPhi);
    CTRDG_Enable(0);
}

extern u16 gCtrdgPrivateWork[];
extern u8 gCtrdgHeaderBuffer[];
extern u8 gCtrdgHeaderNintendoLogo[];
extern vu16 abs_04000300;
extern u32 OS_SetIrqMask(u32);
extern void CTRDGi_LockByProcessor(u32, void *);
extern void CTRDGi_ChangeLatestAccessCycle(void *);
extern void CTRDGi_RestoreAccessCycle(void *);
extern void CTRDGi_UnlockByProcessor(u32, void *);
extern void DC_InvalidateRange(void *, u32);
extern void MI_DmaCopy16(u32, u32, void *, u32);
extern BOOL CTRDG_IsExisting(void);
extern void MIi_CpuCopy32(u32, void *, u32);
extern void DC_FlushAll(void);
extern void CTRDGi_SendtoPxi(u32);
extern void WaitByLoop(u32);
#define IME (*(vu16 *)0x4000208)
#define EXMEM (*(vu16 *)0x4000204)
#pragma push
#pragma opt_propagation off
#pragma opt_strength_reduction off
#pragma opt_common_subs off
void CTRDGi_InitModuleInfo(void) {
    u32 lockState[2];
    u32 accessCycleState[2];
    u32 previousIrqMask;
    u32 previousIme;
    u32 x;
    u32 t;
    u32 one;
    vu16 *pf;
    if (gCtrdgModuleInfoInitStarted.moduleInfoInitStarted != 0) return;
    one = 1;
    gCtrdgModuleInfoInitStarted.moduleInfoInitStarted = one;
    pf = &abs_04000300;
    t = *pf;
    if ((t & 1) == 0) return;
    previousIrqMask = OS_SetIrqMask(0x40000);
    previousIme = IME;
    IME = 1;
    CTRDGi_LockByProcessor(gCtrdgPrivateWork[1], lockState);
    x = (EXMEM & 0x8000) >> 15;
    CTRDGi_ChangeLatestAccessCycle(accessCycleState);
    EXMEM &= ~0x8000;
    DC_InvalidateRange((void *)((u32)gCtrdgHeaderBuffer + 0x80), 0x40);
    MI_DmaCopy16(1, 0x8000080, (void *)((u32)gCtrdgHeaderBuffer + 0x80), 0x40);
    EXMEM = (EXMEM & ~0x8000) | (x << 15);
    CTRDGi_RestoreAccessCycle(accessCycleState);
    CTRDGi_UnlockByProcessor(gCtrdgPrivateWork[1], lockState);
    if (*(u8 *)0x27fff9b != 0 || *(u8 *)0x27fff9a == 0) {
        s32 i;
        u8 *headerBuffer = gCtrdgHeaderBuffer;
        x = 0x27ffc30;
        *(u16 *)x = *(u16 *)(headerBuffer + 0xbe);
        i = 0;
        goto c2;
b2:
        ((u8 *)x + i)[2] = (headerBuffer + i)[0xb5];
        i++;
c2:
        if (i < 3) goto b2;
        *(u16 *)(x + 6) = *(u16 *)(headerBuffer + 0xb0);
        *(u32 *)(x + 8) = *(u32 *)(headerBuffer + 0xac);
        *(u8 *)0x27fff9b = CTRDG_IsExisting() != 0 ? 1 : 0;
        *(u8 *)0x27fff9a = 1;
    }
    MIi_CpuCopy32(0xffff0020, gCtrdgHeaderNintendoLogo, 0x9c);
    DC_FlushAll();
    CTRDGi_SendtoPxi((((u32)gCtrdgHeaderBuffer - 0x2000000) >> 5 << 6) | 1);
    goto cond;
body:
    WaitByLoop(1);
cond:
    if (gCtrdgPrivateWork[0] != 1) goto body;
    IME;
    IME = previousIme;
    OS_SetIrqMask(previousIrqMask);
}

#pragma pop

extern u16 gCtrdgPrivateWork[];
extern void OS_Terminate(void);
void CTRDGi_CallbackForInitModuleInfo(u32 a, u32 data) {
    if ((data & 0x3f) == 1) {
        gCtrdgPrivateWork[0] = 1;
    } else {
        OS_Terminate();
    }
}

extern void CTRDG_TerminateForPulledOut(void);
extern void OS_Terminate(void);
void CTRDGi_PulledOutCallback(u32 a, u32 data) {
    u32 terminateRequested;
    if ((data & 0x3f) == 0x11) {
        if (gCtrdgModuleInfoInitStarted.pulledOutHandled != 0) return;
        terminateRequested = 0;
        if (gCtrdgModuleInfoInitStarted.terminateRequestCallback != 0) {
            terminateRequested = gCtrdgModuleInfoInitStarted.terminateRequestCallback();
        }
        if (terminateRequested != 0) {
            CTRDG_TerminateForPulledOut();
        }
        gCtrdgModuleInfoInitStarted.pulledOutHandled = 1;
    } else {
        OS_Terminate();
    }
}

extern void CTRDGi_SendtoPxi(u32);
extern void OS_Terminate(void);
void CTRDG_TerminateForPulledOut(void) {
    CTRDGi_SendtoPxi(2);
    OS_Terminate();
}

void CTRDGi_CallbackForSetPhi(void) {
    gCtrdgModuleInfoInitStarted.phiAcknowledgement = 0;
}
