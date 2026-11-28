#include "types.h"
#pragma opt_lifetimes off
extern u32 Unit_GetProperty(u32, u32);
extern u32 Unit_GetDirection();
extern void UnitActor_GetWorldPositionByUnit();
static inline BOOL z6(u32 unit) { return Unit_GetProperty(unit, 6) == 0; }
u32 EventScript_GetDirectionTowardTile(u32 unit, s32 targetTileX, s32 targetTileY)
{
    u32 direction;
    s16 worldX;
    s16 worldHeight;
    s16 worldZ;
    s16 targetWorldX;
    s16 targetWorldZ;
    s16 worldXDeltaMagnitude;
    s16 worldZDeltaMagnitude;
    s32 t;
    if (z6(unit)) return 0;
    direction = Unit_GetDirection(unit);
    UnitActor_GetWorldPositionByUnit(unit, &worldX, &worldHeight, &worldZ);
    targetWorldX = targetTileX * 32 + 16;
    targetWorldZ = targetTileY * 32 + 16;
    if (worldX == targetWorldX && worldZ == targetWorldZ) return direction;
    t = worldX - targetWorldX;
    worldXDeltaMagnitude = t < 0 ? -t : t;
    t = worldZ - targetWorldZ;
    worldZDeltaMagnitude = t < 0 ? -t : t;
    if (worldX < targetWorldX) {
        direction = 2;
        if (worldZDeltaMagnitude > worldXDeltaMagnitude) {
            if (worldZ < targetWorldZ) direction = 0; else direction = 3;
        }
        return direction;
    } else if (worldX > targetWorldX) {
        direction = 1;
        if (worldZDeltaMagnitude > worldXDeltaMagnitude) {
            if (worldZ < targetWorldZ) direction = 0; else direction = 3;
        }
        return direction;
    } else if (worldZ < targetWorldZ) {
        direction = 0;
        if (worldXDeltaMagnitude > worldZDeltaMagnitude) {
            if (worldX < targetWorldX) direction = 2; else direction = 1;
        }
        return direction;
    } else if (worldZ > targetWorldZ) {
        direction = 3;
        if (worldXDeltaMagnitude > worldZDeltaMagnitude) {
            if (worldX < targetWorldX) direction = 2; else direction = 1;
        }
        return direction;
    }
    return direction;
}
