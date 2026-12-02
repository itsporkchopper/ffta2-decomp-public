#ifndef FFTA2_SCENE3D_ENVIRONMENT_SELECTION_H
#define FFTA2_SCENE3D_ENVIRONMENT_SELECTION_H

#include "assert_size.h"
#include "types.h"

typedef struct {
    u8 paletteVariantSelector;
    u8 requestKey;
    u16 weatherCommandResourceId;
    u16 backdropCommandResourceId;
    u8 areaKey;
    u8 reserved07;
} Scene3DEnvironmentSelectionRecord;
SYSTEM_DATA_ASSERT_SIZE(Scene3DEnvironmentSelectionRecord, 8);

typedef struct {
    u32 tag;
    u32 sectionByteCount;
    u8 entryCount;
    u8 pad09[3];
    Scene3DEnvironmentSelectionRecord entries[];
} Scene3DEnvironmentSelectionTable;
SYSTEM_DATA_ASSERT_SIZE(Scene3DEnvironmentSelectionTable, 0xc);

#endif
