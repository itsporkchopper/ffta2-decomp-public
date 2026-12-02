#ifndef DIR_CONFIGURED_POSITION_GROUPS_H
#define DIR_CONFIGURED_POSITION_GROUPS_H

#include "types.h"

typedef struct {
    u16 configuredPositionGroupFlagId;
    u8 primaryX;
    u8 primaryY;
    u8 alternatePositions[6][2];
} DirConfiguredPositionGroup;

extern const DirConfiguredPositionGroup gDirFirstPositionGroupFlagId[7];

#endif
