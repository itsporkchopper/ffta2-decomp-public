#include "types.h"

extern void EfxAux_ClearSavedPlaybackRecordByKey(u8);
extern void EfxAux_RemoveTilePositionedPlaybackNodeByKey(u8);

void EfxAux_ReleaseSavedPlaybackNodes(s32 preserveSavedRecords)
{
    s32 i = 0;
    goto cond;
body:
    if (preserveSavedRecords == 0) EfxAux_ClearSavedPlaybackRecordByKey(i);
    EfxAux_RemoveTilePositionedPlaybackNodeByKey(i);
    i++;
cond:
    if (i < 10) goto body;
}
