#include "types.h"
extern u32 gSaveDataPlayTimeClockStorage;
void SaveData_PausePlayTime(void)
{
    gSaveDataPlayTimeClockStorage = 1;
}
