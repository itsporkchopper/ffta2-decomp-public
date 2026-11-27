#include "types.h"
typedef struct { u32 f0; u32 f4; u32 f8; u32 fc; u8 pad10[8]; u32 f18; } D;
extern D gCtrdgModuleInfoInitStarted;
extern u8 gCtrdgTaskThreadWork[];
extern void CTRDGi_InitCommon(void);
extern void PXI_Init(void);
extern s32 PXI_IsCallbackReady(u32, u32);
extern void PXI_SetFifoRecvCallback(u32, void *);
extern void CTRDGi_InitModuleInfo(void);
extern void CTRDGi_CallbackForInitModuleInfo(void);
extern void CTRDGi_PulledOutCallback(void);
extern void CTRDGi_CallbackForSetPhi(void);
extern void CTRDGi_InitTaskThread(void *);
extern void CTRDG_Enable(u32);
void CTRDG_Init(void) {
    if (gCtrdgModuleInfoInitStarted.f8 != 0) return;
    gCtrdgModuleInfoInitStarted.f8 = 1;
    CTRDGi_InitCommon();
    gCtrdgModuleInfoInitStarted.fc = 0;
    PXI_Init();
    while (PXI_IsCallbackReady(0xd, 1) == 0) {
    }
    PXI_SetFifoRecvCallback(0xd, (void *)CTRDGi_CallbackForInitModuleInfo);
    CTRDGi_InitModuleInfo();
    PXI_SetFifoRecvCallback(0xd, 0);
    PXI_SetFifoRecvCallback(0xd, (void *)CTRDGi_PulledOutCallback);
    gCtrdgModuleInfoInitStarted.f18 = 0;
    CTRDGi_InitTaskThread(gCtrdgTaskThreadWork);
    PXI_SetFifoRecvCallback(0x11, (void *)CTRDGi_CallbackForSetPhi);
    CTRDG_Enable(0);
}
