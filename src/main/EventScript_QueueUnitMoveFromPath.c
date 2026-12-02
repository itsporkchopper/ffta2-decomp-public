#include "event_path.h"

extern s32 Unit_ResolveSelector(s32 selector);
extern u32 Map_GetMaskedTileFlags(s32 tileX, s32 tileY);
extern void MI_CpuCopy8(void *sourceAddress, void *destination, u32 byteCount);
extern void MI_CpuFill8(void *destination, s32 fillValue, u32 byteCount);
extern void UnitActor_AnnotateMovementPathByUnit(s32 unit, u8 *movementCommands);
extern void UnitActor_BeginMovementPathByUnit(s32 unit, s32 b, u8 *movementCommands, s32 c);

#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#pragma opt_common_subs off
s32 EventScript_QueueUnitMoveFromPath(EventPathPoint (*pathStorage)[16], s32 unitSelector, s32 pathIndex, s32 movementMode, s32 movementFlags, s32 reverseOrder, s32 removeFlaggedTilePoints)
{
    EventPathPoint *pathPoints = *pathStorage;
    u32 tileFlags;
    EventPathPoint *pathPoint;
    s32 i;
    s32 removedPointCount;
    s32 unflaggedPointCount;
    s32 unit;

    unit = Unit_ResolveSelector(unitSelector);
    if (unit == 0) {
        return 0;
    }
    if (EventPath_CopyPoints(pathPoints, pathIndex, reverseOrder) == 0) {
        return 0;
    }
    if (removeFlaggedTilePoints != 0) {
        unflaggedPointCount = 0;
        i = 0;
        goto c1;
    b1:
        pathPoint = pathPoints + i;
        tileFlags = Map_GetMaskedTileFlags(pathPoint->destinationTileX, pathPoint->destinationTileY);
        if ((tileFlags & 2) == 0) {
            if ((tileFlags & 0x200) == 0) {
                unflaggedPointCount++;
                if (pathPoint->opcode == 0xff) {
                    goto d1;
                }
            }
        }
        i++;
    c1:
        if (i < 16) goto b1;
    d1:
        removedPointCount = 0;
        i = 0;
        goto c2;
    b2:
        pathPoint = pathPoints + i;
        tileFlags = Map_GetMaskedTileFlags(pathPoint->destinationTileX, pathPoint->destinationTileY);
        if ((tileFlags & 2) != 0) goto mv;
        if ((tileFlags & 0x200) == 0) goto inc;
    mv:
        if (pathPoint->opcode == 0xff) {
            goto out;
        }
        MI_CpuCopy8((u8 *)pathStorage + (i + 1) * 4, (u8 *)pathStorage + i * 4,
            (16 - (i + 1 + removedPointCount)) * 4);
        removedPointCount++;
        MI_CpuFill8(pathPoints + (16 - removedPointCount), 0, 4);
        goto c2;
    inc:
        i++;
    c2:
        if (i < unflaggedPointCount) goto b2;
    }
out:
    UnitActor_AnnotateMovementPathByUnit(unit, (u8 *)pathStorage);
    UnitActor_BeginMovementPathByUnit(unit, movementMode, (u8 *)pathStorage, movementFlags);
    return unit;
}
