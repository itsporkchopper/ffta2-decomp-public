#include "types.h"
typedef struct { u8 pad[0x3390]; u16 lo : 13; u16 a : 1; u16 b : 1; u16 c : 1; } S;
extern S *SaveData_GetMainBlock();
extern s32 SystemData_GetTable(s32);
typedef struct { u8 p[3]; u8 f : 1; } E;
extern E *SystemData_GetMenuEntryDefinition(u32);
extern s32 SaveData_GetFlag(u32);
extern void SaveData_SetFlag(s32, s32);
void SaveData_UpdateFlaggedEntryCount(void)
{
    u32 i;
    u16 n = 0;
    if (SystemData_GetTable(0xb) == 0) return;
    i = 0;
    goto cond;
body:
    {
        E *p = SystemData_GetMenuEntryDefinition((u16)i);
        if (p != 0 && p->f) {
            if (SaveData_GetFlag((u16)(i + 0x2e0)) != 0) n = n + 1;
        }
    }
    i++;
cond:
    if ((s32)i < 0x200) goto body;
    SaveData_GetMainBlock()->lo = n;
    if (n >= 0x12c) SaveData_SetFlag(0x7cc, 1);
}
