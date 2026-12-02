#include "types.h"
#include "map_projection.h"
extern s32 abs(s32 x);
extern u32 Rand_NextU32(s32 a);

#pragma opt_propagation off
void UnitActor_CalculateAvoidanceOffsetDirection(s32 kind, s32 dir, s32 tileX, s32 tileY, s8 *directionXOut, s8 *directionZOut)
{
    s32 centerHeight, forwardHeight, backwardHeight, forwardHeightDelta, backwardHeightDelta;
    switch (kind) {
    case 0:
    case 3:
        switch (dir) {
        case 1:
            *directionXOut = 1;
            *directionZOut = 0;
            return;
        case 2:
            *directionXOut = -1;
            *directionZOut = 0;
            return;
        default:
            *directionXOut = 1;
            *directionZOut = 0;
            break;
        }
        break;
    case 1:
    case 2:
        switch (dir) {
        case 0:
            *directionXOut = 0;
            *directionZOut = -1;
            return;
        case 3:
            *directionXOut = 0;
            *directionZOut = 1;
            return;
        default:
            *directionXOut = 0;
            *directionZOut = 1;
            break;
        }
        break;
    default:
        break;
    }
    centerHeight = Map_GetSurfaceHeightAtWorldPosition((s16)(tileX * 32 + 16), (s16)(tileY * 32 + 16));
    forwardHeight = Map_GetSurfaceHeightAtWorldPosition(
        (s16)((tileX + *directionXOut) * 32 + 16), (s16)((tileY + *directionZOut) * 32 + 16));
    if (forwardHeight <= 0) {
        *directionXOut *= -1; *directionZOut *= -1;
        return;
    }
    forwardHeightDelta = forwardHeight - centerHeight;
    backwardHeight = Map_GetSurfaceHeightAtWorldPosition(
        (s16)((tileX - *directionXOut) * 32 + 16), (s16)((tileY - *directionZOut) * 32 + 16));
    if (backwardHeight <= 0) {
        return;
    }
    backwardHeightDelta = backwardHeight - centerHeight;
    if ((forwardHeightDelta < 0 && backwardHeightDelta < 0) || (forwardHeightDelta > 0 && backwardHeightDelta > 0) || forwardHeightDelta == backwardHeightDelta) {
        s32 absForwardHeightDelta = abs(forwardHeightDelta);
        s32 absBackwardHeightDelta = abs(backwardHeightDelta);
        if (absForwardHeightDelta < absBackwardHeightDelta) {
            return;
        }
        if (absForwardHeightDelta > absBackwardHeightDelta) {
            *directionXOut *= -1; *directionZOut *= -1;
            return;
        }
        if (Rand_NextU32(0) % 100 < 50) {
            *directionXOut *= -1; *directionZOut *= -1;
        }
    } else {
        if (forwardHeightDelta > backwardHeightDelta) {
            return;
        }
        *directionXOut *= -1; *directionZOut *= -1;
    }
}
