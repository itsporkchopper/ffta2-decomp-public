#include "types.h"
extern s32 gBattleMenuCurrentTextRequestEnabled;
extern void UiWindow_SetCurrentTextRequestEnabled(s32 v);
extern s32 HelpWindow_IsCreated(void);
extern u16 *AbilityData_GetRecord(s32 v);
extern u32 *SaveData_GetMenuOptionFlags(void);
extern void UiWindow_ReplaceCurrentTextRequestMessage(u32 v);
static inline s32 z(s32 v) { switch (v) { default: return 0; case 0: return 1; } }
void BattleMenu_SetHelpTextRequest(s32 unused, s32 a, s32 b)
{
    u16 *p;
    gBattleMenuCurrentTextRequestEnabled = 0;
    UiWindow_SetCurrentTextRequestEnabled(0);
    if (a == 0) {
        if (b <= 0) return;
        gBattleMenuCurrentTextRequestEnabled = 1;
        p = AbilityData_GetRecord(b);
        UiWindow_SetCurrentTextRequestEnabled(z(HelpWindow_IsCreated()));
        UiWindow_ReplaceCurrentTextRequestMessage(((*SaveData_GetMenuOptionFlags() << 27) >> 31) != 0 ? *p : (u16)(b + 0x3b8 + 0x800));
    } else {
        gBattleMenuCurrentTextRequestEnabled = 1;
        UiWindow_SetCurrentTextRequestEnabled(z(HelpWindow_IsCreated()));
        UiWindow_ReplaceCurrentTextRequestMessage((u16)b);
    }
}
