#include "types.h"

typedef struct {
    u8 pad[0x18];
    u32 locked;
} PowerManagementState;

extern PowerManagementState gPowerManagementState;
extern u32 gPowerWorkLock;
extern s32 OS_GetCpsrIrq(void);
extern void PXIi_HandlerRecvFifoNotEmpty(void);

void PMi_WaitBusy(void)
{
    u32 *q = &gPowerWorkLock;
    if (gPowerManagementState.locked == 0) {
        return;
    }
    do {
        if (OS_GetCpsrIrq() == 0x80) {
            PXIi_HandlerRecvFifoNotEmpty();
        }
    } while (*q != 0);
}
