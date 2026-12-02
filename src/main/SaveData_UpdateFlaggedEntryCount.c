#include "entry_data.h"
#include "save_data.h"
extern SaveMainBlock *SaveData_GetMainBlock(void);
extern s32 SaveData_GetFlag(u32);
extern void SaveData_SetFlag(s32, s32);
void SaveData_UpdateFlaggedEntryCount(void)
{
    u32 i;
    u16 n = 0;
    if (SystemData_GetTable(SYSTEM_DATA_MENU_ENTRY) == 0) return;
    i = 0;
    goto cond;
body:
    {
        MenuEntryDefinition *entryDefinition = SystemData_GetMenuEntryDefinition((u16)i);
        if (entryDefinition != 0 && entryDefinition->gridFlags.shownOnGrid) {
            if (SaveData_GetFlag((u16)(i + 0x2e0)) != 0) n = n + 1;
        }
    }
    i++;
cond:
    if ((s32)i < 0x200) goto body;
    SaveData_GetMainBlock()->deferredEntryState.flaggedEntryCount = n;
    if (n >= 0x12c) SaveData_SetFlag(0x7cc, 1);
}
