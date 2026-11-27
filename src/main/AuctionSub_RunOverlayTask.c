#include "types.h"
typedef struct { u8 pad[0xc]; void (*cb)(s32); } O;
extern char abs_00000005[];
extern void Overlay_LoadSlot(s32);
extern s32 AuctionSub_Main(O *);
extern void Overlay_UnloadCurrent(void);
extern s32 EventScript_GetOverlayLoadHandshakeState(void);
extern void EventScript_StartQueuedModeScript(s32);
void AuctionSub_RunOverlayTask(O *o)
{
    s32 t = 1;
w:
    if (EventScript_GetOverlayLoadHandshakeState() != 1) {
        o->cb(t);
        goto w;
    }
    Overlay_LoadSlot((s32)abs_00000005);
    t = AuctionSub_Main(o);
    Overlay_UnloadCurrent();
    EventScript_StartQueuedModeScript(t);
    t = 1;
    for (;;) {
        o->cb(t);
    }
}
