#include "save_data.h"
extern SaveSecondaryBlock *SaveData_GetSecondaryBlockThunk(void);
SaveEfxPlaybackRecord *EfxAux_GetSavedPlaybackRecordByIndex(s32 recordIndex) {
    SaveEfxPlaybackRecord *playbackRecords = SaveData_GetSecondaryBlockThunk()->efxPlaybackRecords;
    if (recordIndex < 0) recordIndex = 0;
    else if (recordIndex > 9) recordIndex = 9;
    if (playbackRecords[recordIndex].key != 0) return &playbackRecords[recordIndex];
    return 0;
}
