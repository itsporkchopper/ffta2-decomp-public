#include "map_projection.h"
#include "unit_actor.h"

typedef struct CameraMoveTaskYieldView {
    u8 p0[0xc];
    void (*yield)(s32 a);
} CameraMoveTaskYieldView;

extern u32 UnitActor_FindByUnit(u8 *actorManager, u32 unit);
extern s32 Unit_GetBattleSlotProperty(s32 unit, s32 propertyId);
extern void Battle_StartFourPointCameraMove(s32 destinationViewX, s32 destinationViewY, s32 stepCount);
extern s32 Battle_GetCameraMoveState(void);

void Battle_MoveCameraToUnitAndWait(s32 actorManager, s32 unit, s32 unused, CameraMoveTaskYieldView *taskContext)
{
    u8 tilePosition[4];
    s16 screenX, screenY, depth;
    UnitActor *unitActor;
    s32 x, y;

    unitActor = (UnitActor *)UnitActor_FindByUnit((u8 *)actorManager, unit);
    if (unitActor == 0) return;
    if (unitActor->animationEntry == 0) {
        x = (u8)Unit_GetBattleSlotProperty(unit, 0x2e);
        y = (u8)Unit_GetBattleSlotProperty(unit, 0x2f);
    } else {
        Map_WorldToTilePositionVector(tilePosition, unitActor->instance.worldPosition.components);
        x = tilePosition[0];
        y = tilePosition[2];
    }
    Map_ProjectTileSurfacePositionUnadjustedDepth(&screenX, &screenY, &depth, x, y);
    Battle_StartFourPointCameraMove(screenX - 0x80, screenY - 0x78, 0x1e);
    x = 1;
w:
    if (Battle_GetCameraMoveState() != 0) {
        taskContext->yield(x);
        goto w;
    }
}
