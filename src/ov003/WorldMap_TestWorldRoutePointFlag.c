#include "types.h"

extern void WorldMap_IsAreaEntryEnabled(s32);

void WorldMap_TestWorldRoutePointFlag(s32 a) {
    WorldMap_IsAreaEntryEnabled(a + 1);
}
