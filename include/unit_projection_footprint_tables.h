#ifndef UNIT_PROJECTION_FOOTPRINT_TABLES_H
#define UNIT_PROJECTION_FOOTPRINT_TABLES_H

#include "types.h"

typedef struct {
    u16 projectionSpriteResourceIds[5];
    s8 nineTileOffsets[16];
    s8 sixTileOffsets[10];
    s8 threeTileOffsets[4];
} UnitProjectionFootprintTables;

extern const UnitProjectionFootprintTables gUnitActorProjectionSpriteResourceIds;

#endif
