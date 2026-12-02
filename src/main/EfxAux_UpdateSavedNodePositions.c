#include "types.h"

typedef struct { u8 key, tileX, tileY; s8 worldXOffset, worldHeightOffset, worldZOffset; } EfxAuxSavedPlaybackRecordView;

extern EfxAuxSavedPlaybackRecordView *EfxAux_GetSavedPlaybackRecordByIndex(s32);
extern void EfxAux_CreateTilePositionedPlaybackNode(u8, u8, u8, s8, s32, s32);

void EfxAux_UpdateSavedNodePositions(void)
{
    s32 i = 0;
    goto cond;
body:
    {
        EfxAuxSavedPlaybackRecordView *p = EfxAux_GetSavedPlaybackRecordByIndex(i);
        if (p) EfxAux_CreateTilePositionedPlaybackNode(p->key, p->tileX, p->tileY, p->worldXOffset, p->worldHeightOffset, p->worldZOffset);
    }
    i++;
cond:
    if (i < 10) goto body;
}
