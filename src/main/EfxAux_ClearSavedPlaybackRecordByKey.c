#include "save_data.h"
extern SaveSecondaryBlock *SaveData_GetSecondaryBlockThunk(void);
extern void MI_CpuFill8(void *, u32, u32);
void EfxAux_ClearSavedPlaybackRecordByKey(u32 key) {
    SaveEfxPlaybackRecord *playbackRecord = SaveData_GetSecondaryBlockThunk()->efxPlaybackRecords;
    s32 i = 0;
    goto cond;
body:
    if (key == playbackRecord->key) {
        MI_CpuFill8(playbackRecord, 0, 8);
        return;
    }
    i++;
    playbackRecord++;
cond:
    if (i < 10) goto body;
}
