#include "types.h"

typedef struct { s16 f0; u8 p[0xa]; void (*cb)(s32); } Self;
extern s8 gWirelessSessionStartOrExitSelectionStorage;
extern s8 gWirelessSessionDone;
extern s8 gWirelessResult;
extern void Wireless_RunSessionTask(void);
extern void SoftReset_SetInhibit(s32 a);
extern void System_NoOpBeforeNameEntryOrWirelessUi(void);
extern void Wireless_InitUi(void *a);
extern void Rand_NextU32(s32 a);
extern u32 Task_Create(s32 a, void *b, s32 c, s32 d);
extern void Task_Kill(u32 a);
extern void Wireless_DestroyUi(void *a);
extern void EventScript_NoOpNameEntryCompletionCallback(void);
extern void SoftReset_ClearInhibit(s32 a);

s32 Wireless_Main(Self *self)
{
    s8 *p;
    u32 h;
    s32 r;
    s32 v;

    SoftReset_SetInhibit(1);
    System_NoOpBeforeNameEntryOrWirelessUi();
    Wireless_InitUi(self);
    p = &gWirelessSessionStartOrExitSelectionStorage;
    r = -1;
    for (;;) {
        v = *p;
        if (v != 0) break;
        Rand_NextU32(0);
        self->cb(1);
    }
    switch (v) {
    case 1:
        gWirelessSessionDone = 0;
        h = Task_Create(6, Wireless_RunSessionTask, 0x4000, self->f0);
        for (;;) {
            if (gWirelessSessionDone != 0) break;
            self->cb(1);
        }
        Task_Kill(h);
        switch (gWirelessResult) {
        case 0: break;
        case 1: r = 1; break;
        case 2: r = 2; break;
        case 3: r = -2; break;
        case 5: r = -4; break;
        case 4: r = -6; break;
        case 6: r = -5; break;
        case 7: r = -3; break;
        }
        break;
    case 2:
        r = 2;
        break;
    }
    Wireless_DestroyUi(self);
    EventScript_NoOpNameEntryCompletionCallback();
    SoftReset_ClearInhibit(1);
    return r;
}
