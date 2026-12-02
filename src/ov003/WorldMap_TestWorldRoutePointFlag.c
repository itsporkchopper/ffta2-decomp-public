#include "types.h"

extern s32 WorldMap_IsAreaEntryEnabled(u32 areaId);

s32 WorldMap_TestWorldRoutePointFlag(s32 routePointIndex) {
    return WorldMap_IsAreaEntryEnabled((u32)routePointIndex + 1);
}
