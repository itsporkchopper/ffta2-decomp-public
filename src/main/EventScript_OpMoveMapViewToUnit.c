#include "event_script_opcode.h"
extern s32 Unit_ResolveSelector(u32);
extern void Unit_GetTilePosition(s32, u8 *, u8 *);
extern u32 Map_GetTileHeight(u32, u32);
extern void Map_ProjectTilePosition(s16 *, s16 *, u8 *, u32, ...);
extern s32 EventScript_MoveMapView(s32, s32, u32, u32);
extern void EventScript_IsMapViewMoveDone(void);
s32 EventScript_OpMoveMapViewToUnit(EventScriptContext *opcodeContext, u8 *command)
{
    u32 *scriptView = (u32 *)opcodeContext;
    s16 xy[2];
    u8 pad[2];
    u8 a[2];
    s32 r;
    u32 b;
    r = Unit_ResolveSelector(command[2]);
    if (r == 0) return 0x10;
    Unit_GetTilePosition(r, &a[1], &a[0]);
    b = a[0];
    Map_ProjectTilePosition(&xy[1], &xy[0], pad, a[1], Map_GetTileHeight(a[1], b), b);
    xy[1] -= 0x80;
    xy[0] -= 0x74;
    r = EventScript_MoveMapView(xy[1], xy[0], command[3], command[4]);
    if (r != 0x10)
        scriptView[7] = (u32)EventScript_IsMapViewMoveDone;
    return r;
}
