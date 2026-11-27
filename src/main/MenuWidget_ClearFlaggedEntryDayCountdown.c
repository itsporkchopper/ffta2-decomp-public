#include "types.h"
extern s32 SaveData_GetFlag(u32);
extern s32 MenuWidget_GetSavedEntryState(u32);
extern void MenuWidget_TransitionEntryState(u32, s32, s32);
extern u8 *MenuWidget_GetSavedEntryRecord(u32);
void MenuWidget_ClearFlaggedEntryDayCountdown(u32 x)
{
    if (x >= 0x200) {
        return;
    }
    if (SaveData_GetFlag((u16)(x + 0x2e0)) == 0) {
        return;
    }
    if (MenuWidget_GetSavedEntryState(x) != 9) {
        return;
    }
    MenuWidget_TransitionEntryState(x, 0xd, 0);
    MenuWidget_GetSavedEntryRecord(x)[1] = 0;
}
