#include "types.h"
typedef struct {
    u16 loadState, mapId;
    u8 p4[8];
    u32 layerDrawingEnabled : 1; u32 f1b : 1; u32 cursorTileDrawingEnabled : 1; u32 tileHighlightDrawingEnabled : 1; u32 textureAnimationUpdatesEnabled : 1; u32 f5 : 1; u32 f6 : 1; u32 drawStateChanged : 1; u32 f8 : 24;
    u8 p10[0x20];
    u32 viewScaleFx12;
    u8 p34[0x98];
    u32 polygonMode;
    u32 fd0;
    u32 textureDestinationOffset;
    u32 fd8;
    u32 textureByteCapacity;
    u16 paletteDestinationOffset;
    u16 he2;
    u16 paletteByteCapacity;
    u8 pe6[0xc4];
    u16 paletteTransferByteCount;
    u32 textureTransferByteCount;
} MapResetContextPrefixView;
extern MapResetContextPrefixView *gMapControl;
extern void MI_CpuFill8(void *, s32, s32);
extern void MapView_SetPosition(MapResetContextPrefixView *, s32, s32);
extern void Color_ResetRgbaToWhite(void *);
void Map_ResetViewAndRenderState(void)
{
    if (gMapControl == 0) return;
    MI_CpuFill8((u8 *)gMapControl + 0x20, 0, 0xf0);
    MapView_SetPosition(gMapControl, 0x180, 0xb0);
    gMapControl->viewScaleFx12 = 0x1000;
    gMapControl->polygonMode = 0;
    Color_ResetRgbaToWhite((u8 *)gMapControl + 0xd0);
    gMapControl->textureDestinationOffset = 0;
    gMapControl->textureByteCapacity = 0x2a000;
    gMapControl->paletteDestinationOffset = 0x2e00;
    gMapControl->paletteByteCapacity = 0x1000;
    gMapControl->layerDrawingEnabled = 1;
    gMapControl->cursorTileDrawingEnabled = 1;
    gMapControl->tileHighlightDrawingEnabled = 1;
    gMapControl->textureAnimationUpdatesEnabled = 1;
    gMapControl->f6 = 1;
    gMapControl->drawStateChanged = 1;
    gMapControl->loadState = 0;
    gMapControl->mapId = 0xffff;
    gMapControl->textureTransferByteCount = 0;
    gMapControl->paletteTransferByteCount = 0;
}
