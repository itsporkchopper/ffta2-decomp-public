#include "types.h"
typedef struct { u8 pad[0xc]; void (*yieldCallback)(s32); } AuctionSubTaskView;
extern char abs_00000005[];
extern void Overlay_LoadSlot(s32);
extern s32 AuctionSub_Main(AuctionSubTaskView *);
extern void Overlay_UnloadCurrent(void);
extern s32 EventScript_GetOverlayLoadHandshakeState(void);
extern void EventScript_StartQueuedModeScript(s32);
void AuctionSub_RunOverlayTask(AuctionSubTaskView *task)
{
    s32 t = 1;
w:
    if (EventScript_GetOverlayLoadHandshakeState() != 1) {
        task->yieldCallback(t);
        goto w;
    }
    Overlay_LoadSlot((s32)abs_00000005);
    t = AuctionSub_Main(task);
    Overlay_UnloadCurrent();
    EventScript_StartQueuedModeScript(t);
    t = 1;
    for (;;) {
        task->yieldCallback(t);
    }
}
