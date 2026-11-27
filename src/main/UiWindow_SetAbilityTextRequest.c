#include "types.h"

extern void UiWindow_SetCurrentTextRequestEnabled(s32 a);
extern void UiWindow_AdvanceCurrentTextRequest(void);
extern u16 *AbilityData_GetRecord(s32 a);
extern void MI_CpuFill8(void *p, s32 v, s32 n);
extern void UiWindow_ReplaceAlternatingTextRequest(s32 a, void *b);
extern u32 *SaveData_GetMenuOptionFlags(void);
extern void UiWindow_ReplaceCurrentTextRequestMessage(u32 a);

void UiWindow_SetAbilityTextRequest(s32 unused, s32 n, s32 flag)
{
    u32 buf[3];
    u16 *p;
    if (flag != 0) {
        UiWindow_SetCurrentTextRequestEnabled(0);
        UiWindow_AdvanceCurrentTextRequest();
    }
    if (n == 0) return;
    if (n < 1) return;
    if (n > 0x335) return;
    p = AbilityData_GetRecord(n);
    if (flag != 0) {
        MI_CpuFill8(buf, 0, 12);
        UiWindow_ReplaceAlternatingTextRequest(0, buf);
        UiWindow_SetCurrentTextRequestEnabled(1);
    }
    UiWindow_ReplaceCurrentTextRequestMessage((((*SaveData_GetMenuOptionFlags() << 27) >> 31) != 0) ? *p : (u16)(n + 0x3b8 + 0x800));
}
