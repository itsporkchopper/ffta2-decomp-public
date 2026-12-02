#include "map_projection.h"

typedef struct {
    u8 pad0[0xc];
    s32 translationX;
    s32 translationY;
    s32 translationZ;
} EfxAuxTilePlaybackTranslationNodeView;

extern EfxAuxTilePlaybackTranslationNodeView *EfxAux_CreateKeyedPlaybackNode(u8);
extern s32 Map_IsLoaded(void);
extern double _dflt(s32);
extern s32 _dfix(double);

s32 EfxAux_CreateTilePositionedPlaybackNode(u8 key, u32 tileX, u32 tileY, s32 worldXOffset, s8 worldHeightOffset, s8 worldZOffset)
{
    EfxAuxTilePlaybackTranslationNodeView *playbackNode;
    s16 worldPosition[3];
    s16 screenX, screenY, drawDepth;
    s16 worldX, worldHeight, worldZ;

    playbackNode = EfxAux_CreateKeyedPlaybackNode(key);
    if (playbackNode == 0) return 0;
    if (Map_IsLoaded() != 0) {
        Map_GetTileSurfaceWorldPosition(&worldX, &worldHeight, &worldZ, tileX, tileY);
        worldX = worldX + worldXOffset;
        worldHeight = worldHeight + worldHeightOffset;
        worldPosition[0] = worldX;
        worldPosition[1] = worldHeight;
        worldZ = worldZ + worldZOffset;
        worldPosition[2] = worldZ;
        Map_ProjectWorldPosition(&screenX, &screenY, &drawDepth, worldX, worldHeight, worldZ);
        playbackNode->translationX = (screenX * 0x1000) / 100;
        playbackNode->translationY = (-screenY * 0x1000) / 100;
        drawDepth = drawDepth + Map_GetWorldPositionDepthOffsetThunk(worldPosition);
        playbackNode->translationZ = _dfix(128.0 * (0.2 * _dflt(drawDepth)));
    }
    return 1;
}
