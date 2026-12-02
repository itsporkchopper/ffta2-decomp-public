#include "save_data.h"

extern SaveMetadata *SaveData_GetMetadata(void);
void SaveData_IncrementPlayTimeSecond(void)
{
    SaveMetadata *saveMetadata = SaveData_GetMetadata();
    if (++saveMetadata->playTimeSeconds < 0x3c) return;
    saveMetadata->playTimeSeconds = 0;
    if (++saveMetadata->playTimeMinutes < 0x3c) return;
    saveMetadata->playTimeMinutes = 0;
    saveMetadata->playTimeHours++;
    if (saveMetadata->playTimeHours < 0x3e8) return;
    saveMetadata->playTimeHours = 0x3e7;
    saveMetadata->playTimeMinutes = 0x3b;
    saveMetadata->playTimeSeconds = 0x3b;
}
