#include "types.h"

typedef struct {
    u16 isInitialized;
    u8 pad2[0xe];
    u32 f10;
    u8 pad14[4];
    u32 f18;
    u32 f1c;
} PowerManagementState;

typedef struct {
    u16 a;
    u8 pad[6];
} E;

extern PowerManagementState gPowerManagementState;
extern E gPowerRegisterResults[];
extern u32 gPowerMutex;
extern void PXI_Init(void);
extern s32 PXI_IsCallbackReady(u32, u32);
extern void PXI_SetFifoRecvCallback(u32, void *);
extern void OS_InitMutex(void *);
extern void PMi_CommonCallback(void);

void PM_Init(void)
{
    s32 i;
    if (gPowerManagementState.isInitialized != 0) {
        return;
    }
    gPowerManagementState.isInitialized = 1;
    gPowerManagementState.f18 = 0;
    gPowerManagementState.f1c = 0;
    PXI_Init();
    while (PXI_IsCallbackReady(8, 1) == 0) {
    }
    PXI_SetFifoRecvCallback(8, PMi_CommonCallback);
    for (i = 0; i < 5; i++) {
        gPowerRegisterResults[i].a = 0;
    }
    OS_InitMutex(&gPowerMutex);
    gPowerManagementState.f10 = *(u32 *)0x27ffc3c;
}
