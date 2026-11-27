#include "types.h"

typedef struct {
    u8 pad0[0xc];
    s32 translationX;
    s32 translationY;
    s32 translationZ;
} EfxAuxTilePlaybackTranslationNodeView;

typedef struct { s16 worldX, worldHeight, worldZ; } EfxAuxTileWorldPosition;

extern EfxAuxTilePlaybackTranslationNodeView *EfxAux_CreateKeyedPlaybackNode(u8);
extern s32 Map_IsLoaded(void);
extern void Map_GetTileSurfaceWorldPosition(s16 *, s16 *, s16 *, u32, u32);
extern void Map_ProjectWorldPosition(s16 *, s16 *, s16 *, s32, s32, s32);
extern s32 Map_GetWorldPositionDepthOffsetThunk(EfxAuxTileWorldPosition *);
extern double _dflt(s32);
extern s32 _dfix(double);

s32 EfxAux_CreateTilePositionedPlaybackNode(u8 key, u32 tileX, u32 tileY, s32 worldXOffset, s8 worldHeightOffset, s8 worldZOffset)
{
    EfxAuxTilePlaybackTranslationNodeView *playbackNode;
    EfxAuxTileWorldPosition worldPosition;
    s16 screenX, screenY, drawDepth;
    s16 worldX, worldHeight, worldZ;

    playbackNode = EfxAux_CreateKeyedPlaybackNode(key);
    if (playbackNode == 0) return 0;
    if (Map_IsLoaded() != 0) {
        Map_GetTileSurfaceWorldPosition(&worldX, &worldHeight, &worldZ, tileX, tileY);
        worldX = worldX + worldXOffset;
        worldHeight = worldHeight + worldHeightOffset;
        worldPosition.worldX = worldX;
        worldPosition.worldHeight = worldHeight;
        worldZ = worldZ + worldZOffset;
        worldPosition.worldZ = worldZ;
        Map_ProjectWorldPosition(&screenX, &screenY, &drawDepth, worldX, worldHeight, worldZ);
        playbackNode->translationX = (screenX << 12) / 100;
        playbackNode->translationY = (-screenY << 12) / 100;
        drawDepth = drawDepth + Map_GetWorldPositionDepthOffsetThunk(&worldPosition);
        playbackNode->translationZ = _dfix(128.0 * (0.2 * _dflt(drawDepth)));
    }
    return 1;
}
