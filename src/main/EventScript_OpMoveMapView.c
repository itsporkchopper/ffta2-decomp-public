#include "types.h"
extern s32 EventScript_MoveMapView(s32, s32, u32, u32);
extern void EventScript_IsMapViewMoveDone(void);
s32 EventScript_OpMoveMapView(u32 *o, u8 *p)
{
    s32 r = EventScript_MoveMapView((s16)(p[2] | (p[3] << 8)), (s16)(p[4] | (p[5] << 8)), p[6], p[7]);
    if (r != 0x10)
        o[7] = (u32)EventScript_IsMapViewMoveDone;
    return r;
}
