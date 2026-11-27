#include "types.h"

typedef struct {
    u16 a;
    u8 b;
    s8 c;
    u8 f : 1;
    u8 g : 7;
    u8 pad;
} P;

extern u32 gBattleMenuCurrentTextRequestEnabled;
extern s32 UiTextPanel_GetStateById(s32 a);
extern s32 HelpWindow_IsClosed(void);
extern s32 HelpWindow_IsReady(void);
extern u16 BattleMenu_GetSelectedChoiceHelpMessageId(void *s);
extern void UiTextPanel_SetNormalBrightnessById(s32 a, s32 b);
extern void UiWindow_SetCurrentTextRequestEnabled(u32 a);
extern void Sound_PlayMenuEffect(s32 a);
extern void MI_CpuFill8(void *p, s32 v, s32 n);
extern void HelpWindow_SetMessageWindowFlagNine(s32 a);
extern void HelpWindow_CreateFromRequest(void *p);
extern void HelpWindow_RequestClose(void);
extern void HelpWindow_UpdateFromRequest(void *p);

s32 BattleMenu_ToggleOrUpdateHelpWindow(u8 *s, s32 n)
{
    P p;
    u16 v;
    if (UiTextPanel_GetStateById(0x10) != 4) {
        return 0;
    }
    if (HelpWindow_IsClosed() != 0) {
        if (n == 0) {
            v = BattleMenu_GetSelectedChoiceHelpMessageId(s);
            if (v == 0xffff) {
                UiTextPanel_SetNormalBrightnessById(0x10, 0);
                UiWindow_SetCurrentTextRequestEnabled(gBattleMenuCurrentTextRequestEnabled);
                Sound_PlayMenuEffect(10);
            } else {
                UiWindow_SetCurrentTextRequestEnabled(0);
                UiTextPanel_SetNormalBrightnessById(0x10, 1);
                MI_CpuFill8(&p, 0, 6);
                p.a = v;
                p.f = 1;
                p.c = -16;
                HelpWindow_SetMessageWindowFlagNine(1);
                HelpWindow_CreateFromRequest(&p);
                *(u16 *)(s + 0x7d8) = v;
                return 3;
            }
        }
    } else if (HelpWindow_IsReady() != 0) {
        if (n == 0) {
            UiWindow_SetCurrentTextRequestEnabled(gBattleMenuCurrentTextRequestEnabled);
            HelpWindow_RequestClose();
            return 6;
        }
        v = BattleMenu_GetSelectedChoiceHelpMessageId(s);
        if (*(u16 *)(s + 0x7d8) != v && v != 0xffff) {
            MI_CpuFill8(&p, 0, 6);
            p.b = 0xff;
            p.a = v;
            p.f = 1;
            p.c = -16;
            HelpWindow_UpdateFromRequest(&p);
            *(u16 *)(s + 0x7d8) = v;
            UiTextPanel_SetNormalBrightnessById(0x10, 1);
            return 3;
        }
    }
    return 0;
}
