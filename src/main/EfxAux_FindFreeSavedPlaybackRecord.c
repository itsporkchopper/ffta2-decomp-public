#include "save_data.h"
extern SaveSecondaryBlock *SaveData_GetSecondaryBlockThunk(void);
u8 *EfxAux_FindFreeSavedPlaybackRecord(void) {
    s32 i;
    SaveEfxPlaybackRecord *playbackRecord = SaveData_GetSecondaryBlockThunk()->efxPlaybackRecords;
    i = 0;
    goto cond;
body:
    if (playbackRecord->key == 0) return (u8 *)playbackRecord;
    i++;
    playbackRecord++;
cond:
    if (i < 10) goto body;
    return 0;
}
