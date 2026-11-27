#include "types.h"
typedef struct { u8 pad[0xc]; void (*cb)(s32); } O;
extern char abs_0000000d[];
extern s8 gWirelessOverlayStatusBytes[];
extern s32 EventScript_GetOverlayLoadHandshakeState(void);
extern void EventScript_SetOverlayLoadHandshakeState(s32 v);
extern void Overlay_LoadSlot(s32 v);
extern s32 Wireless_Main(O *o);
extern void Overlay_UnloadCurrent(void);
void Wireless_RunOverlayTask(O *o)
{
    s32 one;
    gWirelessOverlayStatusBytes[3] = 0;
    gWirelessOverlayStatusBytes[0] = 1;
    gWirelessOverlayStatusBytes[2] = 0;
    one = 1;
    for (;;) {
        if (EventScript_GetOverlayLoadHandshakeState() == 1) break;
        o->cb(one);
    }
    EventScript_SetOverlayLoadHandshakeState(2);
    Overlay_LoadSlot((s32)abs_0000000d);
    gWirelessOverlayStatusBytes[2] = Wireless_Main(o);
    gWirelessOverlayStatusBytes[0] = 0;
    Overlay_UnloadCurrent();
    for (;;) {
        one = 1;
        o->cb(one);
    }
}
