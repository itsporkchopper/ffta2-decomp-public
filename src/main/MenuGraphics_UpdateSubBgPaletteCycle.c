#include "types.h"
extern s32 gMenuGraphicsSubTilemapSceneControl;
extern u16 gMenuGraphicsSubBgPaletteCycleColors[];
extern u8 gMenuGraphicsSubBgPaletteCycleUploadBuffer[];
extern s32 MenuGraphics_GetSavedSubTilemapVariant(void);
extern void MI_CpuCopy8(void *dst, void *src, s32 n);
extern void TransferQueue_Push(s32 a, s32 b, void *c, s32 d);
extern char abs_000001a2[];
void MenuGraphics_UpdateSubBgPaletteCycle(void)
{
    if (MenuGraphics_GetSavedSubTilemapVariant() == 0) return;
    gMenuGraphicsSubTilemapSceneControl--;
    if (gMenuGraphicsSubTilemapSceneControl == -1) gMenuGraphicsSubTilemapSceneControl = 0x59;
    MI_CpuCopy8(&gMenuGraphicsSubBgPaletteCycleColors[gMenuGraphicsSubTilemapSceneControl / 6], gMenuGraphicsSubBgPaletteCycleUploadBuffer, 0x1e);
    TransferQueue_Push(0x1f, 0x1a2, gMenuGraphicsSubBgPaletteCycleUploadBuffer, 0x1e);
}
