#include "types.h"
extern u32 gSaveDataPlayTimeClockStorage;
void SaveData_ResumePlayTime(void)
{
    gSaveDataPlayTimeClockStorage = 0;
}
