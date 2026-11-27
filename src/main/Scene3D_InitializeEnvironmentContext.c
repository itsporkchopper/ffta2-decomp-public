#include "types.h"

typedef struct { u8 paletteVariantSelector, b, c, d, e, f, g, h; } Scene3DEnvironmentSelectionRecordView;
typedef struct { u32 f0; u8 pad[4]; u8 entryCount; u8 p9[3]; Scene3DEnvironmentSelectionRecordView entries[1]; } Scene3DEnvironmentSelectionTableView;
typedef struct { u8 paletteVariantSelector, b, c; } Scene3DEnvironmentSelectionKey;

typedef struct {
    u8 p0[6];
    u8 alpha;
    u8 p7;
    u32 colorMode;
    u8 colorAndIntensity[4];
} Scene3DEnvironmentLayerControlView;

typedef struct {
    u8 p0[4];
    s16 defaultMinimumX, defaultMinimumY, defaultMaximumX, defaultMaximumY;
    u8 pc[4];
    s16 minimumX, minimumY, maximumX, maximumY;
    Scene3DEnvironmentLayerControlView layers[2];
    u8 weatherTextureResourceId;
    u8 p39[7];
    u32 flags;
    u8 p44[3];
    u8 elementVertexOriginMode;
} Scene3DEnvironmentInitializationPrefixView;

typedef struct {
    u32 f0;
    u8 p4[0x40];
    u8 f44, f45, f46, f47;
} Dummy;

extern Scene3DEnvironmentInitializationPrefixView *gScene3DEnvironmentContextPointerStorage;
extern void MI_CpuFill8(void *, s32, s32);
extern void Color_ResetRgbaToWhite(void *);
extern s32 Map_GetViewBounds(void *);

#pragma opt_strength_reduction off
#pragma opt_lifetimes off
BOOL Scene3D_InitializeEnvironmentContext(void *environmentContext, Scene3DEnvironmentSelectionTableView *selectionTable, Scene3DEnvironmentSelectionKey *selectionKey)
{
    s32 i;
    u32 defaultLayerColorMode;
    Scene3DEnvironmentLayerControlView *layer;
    Scene3DEnvironmentSelectionRecordView *selectionRecord;
    s32 selectionRecordCount;

    gScene3DEnvironmentContextPointerStorage = environmentContext;
    MI_CpuFill8(environmentContext, 0, 0x98);
    i = 0;
    defaultLayerColorMode = 0;
    *(Scene3DEnvironmentSelectionTableView **)gScene3DEnvironmentContextPointerStorage = selectionTable;
    ((u8 *)gScene3DEnvironmentContextPointerStorage)[0x44] = 0;
    goto c0;
b0:
    layer = &gScene3DEnvironmentContextPointerStorage->layers[i];
    layer->colorMode = defaultLayerColorMode;
    Color_ResetRgbaToWhite(layer->colorAndIntensity);
    layer->alpha = 0x1f;
    i++;
c0:
    if (i < 2) goto b0;
    gScene3DEnvironmentContextPointerStorage->flags |= 0x20;
    gScene3DEnvironmentContextPointerStorage->flags |= 0x40;
    gScene3DEnvironmentContextPointerStorage->weatherTextureResourceId = 0xff;
    if (Map_GetViewBounds((u8 *)gScene3DEnvironmentContextPointerStorage + 4) == 0) {
        gScene3DEnvironmentContextPointerStorage->defaultMinimumX = 0x100;
        gScene3DEnvironmentContextPointerStorage->defaultMinimumY = 0;
        gScene3DEnvironmentContextPointerStorage->defaultMaximumX = 0x300;
        gScene3DEnvironmentContextPointerStorage->defaultMaximumY = 0x200;
    }
    i = 0;
    gScene3DEnvironmentContextPointerStorage->minimumX = gScene3DEnvironmentContextPointerStorage->defaultMinimumX;
    gScene3DEnvironmentContextPointerStorage->minimumY = gScene3DEnvironmentContextPointerStorage->defaultMinimumY;
    gScene3DEnvironmentContextPointerStorage->maximumX = gScene3DEnvironmentContextPointerStorage->defaultMaximumX;
    gScene3DEnvironmentContextPointerStorage->maximumY = gScene3DEnvironmentContextPointerStorage->defaultMaximumY;
    gScene3DEnvironmentContextPointerStorage->elementVertexOriginMode = i;
    if (selectionTable == 0) {
        return i;
    }
    selectionRecordCount = selectionTable->entryCount;
    if (selectionRecordCount == 0) goto out;
    selectionRecord = selectionTable->entries;
    goto c1;
b1:
    if (selectionKey->c == 0xff && selectionRecord->g != 0xff) goto nx;
    if (selectionRecord->g != 0xff && selectionRecord->g != selectionKey->c) goto nx;
    if (selectionRecord->paletteVariantSelector == selectionKey->paletteVariantSelector && selectionRecord->b == selectionKey->b) {
        ((u8 *)gScene3DEnvironmentContextPointerStorage)[0x45] = i;
        goto done;
    }
nx:
    i++;
    selectionRecord++;
c1:
    if (i < selectionRecordCount) goto b1;
done:
    if (i >= selectionTable->entryCount) goto out;
    ((u8 *)gScene3DEnvironmentContextPointerStorage)[0x44] = 1;
    return 1;
out:
    return 0;
}
