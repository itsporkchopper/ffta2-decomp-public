#include "unit_projection_footprint_tables.h"

// linker-alias: gUnitNineTileFootprintOffsets gUnitActorProjectionSpriteResourceIds 10 .rodata
// linker-alias: gUnitSixTileFootprintOffsets gUnitActorProjectionSpriteResourceIds 26 .rodata
// linker-alias: gUnitThreeTileFootprintOffsets gUnitActorProjectionSpriteResourceIds 36 .rodata
const UnitProjectionFootprintTables gUnitActorProjectionSpriteResourceIds = {
    { 0x92, 0x93, 0x94, 0x94, 0x94 },
    { -1, -1,   0, -1,   1, -1,  -1,  0,   1,  0,  -1,  1,   0,  1,   1,  1 },
    { -1,  0,   1,  0,  -1,  1,   0,  1,   1,  1 },
    { -1,  0,   1,  0 },
};
