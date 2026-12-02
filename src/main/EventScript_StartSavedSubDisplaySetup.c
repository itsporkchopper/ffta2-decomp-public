#include "save_data.h"

extern s32 SaveData_GetSelectedMessageIndex(void);
extern s32 SaveData_GetByteVariable(s32);
extern SaveSecondaryBlock *SaveData_GetSecondaryBlockThunk(void);
extern void MenuGraphics_StartSubDisplaySetupTask(s32, s32, u32, u32);

void EventScript_StartSavedSubDisplaySetup(void)
{
    u16 lowerTextMessageId = SaveData_GetSelectedMessageIndex() + 0x3a98;
    u16 upperTextMessageId = SaveData_GetByteVariable(0x172) + 0x36b0;
    if (!SaveData_GetSecondaryBlockThunk()->controlFlags.bit13) lowerTextMessageId = 0;
    if (!SaveData_GetSecondaryBlockThunk()->controlFlags.battleStartTextRequested) upperTextMessageId = 0;
    MenuGraphics_StartSubDisplaySetupTask(0, SaveData_GetSecondaryBlockThunk()->controlFlags.unitPresentationRecorded != 0, upperTextMessageId, lowerTextMessageId);
}
