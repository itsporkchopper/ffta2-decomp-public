#include "world_map_mini_graphics.h"

typedef struct SpriteEntryView {
    s8 used;
    u8 priority;
    s16 x;
    s16 y;
    s16 metadataIndex;
    u8 pad[2];
} SpriteEntryView;

typedef struct WorldMapMiniSpriteDrawStateView {
    u8 pad0[0x264];
    SpriteEntryView spriteEntries[0x30];
    u32 spriteDrawingEnabled;
    WorldMapMiniGraphicsResources graphics;
} WorldMapMiniSpriteDrawStateView;

extern u8 *gWorldMapMiniRuntimeState;
extern void SubOam_ClearRange(s32, s32);
extern void MenuGraphics_DrawSubSprites(s32, MenuGraphicsSpriteList *, s32, s32, u32, u32, s32, u32);
extern void MenuGraphics_QueueSubOam(void);

#pragma opt_strength_reduction off
void WorldMapMini_DrawSprites(void)
{
    s32 i;
    if (((WorldMapMiniSpriteDrawStateView *)gWorldMapMiniRuntimeState)->spriteDrawingEnabled == 0) {
        return;
    }
    SubOam_ClearRange(0, -1);
    i = 0;
    goto cond;
body: {
        WorldMapMiniSpriteDrawStateView *worldMapMiniRuntimeState = (WorldMapMiniSpriteDrawStateView *)gWorldMapMiniRuntimeState;
        SpriteEntryView *spriteEntry = &worldMapMiniRuntimeState->spriteEntries[i];
        if (spriteEntry->used != 0) {
            MenuGraphics_DrawSubSprites(-1, worldMapMiniRuntimeState->graphics.objSprites.lists + spriteEntry->metadataIndex, spriteEntry->x, spriteEntry->y, spriteEntry->priority, 0, -1, 0);
        }
    }
    i++;
cond:
    if (i < 0x30) goto body;
    MenuGraphics_QueueSubOam();
}
#pragma opt_strength_reduction reset
