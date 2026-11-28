#include "event_script_opcode.h"
extern s32 EventScript_MoveMapView(s32, s32, u32, u32);
extern void EventScript_IsMapViewMoveDone(void);
s32 EventScript_OpMoveMapView(EventScriptContext *opcodeContext, u8 *p)
{
    u32 *o = (u32 *)opcodeContext;
    s32 r = EventScript_MoveMapView((s16)(p[2] | (p[3] << 8)), (s16)(p[4] | (p[5] << 8)), p[6], p[7]);
    if (r != 0x10)
        o[7] = (u32)EventScript_IsMapViewMoveDone;
    return r;
}
