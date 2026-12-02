#include "map_projection.h"
#include "event_script_context.h"
extern s32 Unit_ResolveSelector(u32);
extern void Unit_GetTilePosition(s32, u8 *, u8 *);
extern u8 Map_GetTileHeight(s32 tileX, s32 tileY);
extern s32 EventScript_MoveMapView(s32, s32, u32, u32);
extern s32 EventScript_IsMapViewMoveDone(void);
s32 EventScript_OpMoveMapViewToUnit(EventScriptContext *opcodeContext, u8 *command)
{
    s16 viewPosition[2];
    s16 depth;
    u8 tilePosition[2];
    s32 r;
    u32 tileY;
    r = Unit_ResolveSelector(command[2]);
    if (r == 0) return 0x10;
    Unit_GetTilePosition(r, &tilePosition[1], &tilePosition[0]);
    tileY = tilePosition[0];
    Map_ProjectTilePosition(&viewPosition[1], &viewPosition[0], &depth, tilePosition[1], Map_GetTileHeight(tilePosition[1], tileY), tileY);
    viewPosition[1] -= 0x80;
    viewPosition[0] -= 0x74;
    r = EventScript_MoveMapView(viewPosition[1], viewPosition[0], command[3], command[4]);
    if (r != 0x10)
        opcodeContext->waitPredicate = EventScript_IsMapViewMoveDone;
    return r;
}
