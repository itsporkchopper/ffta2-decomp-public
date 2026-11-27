#include "types.h"
typedef struct { u8 pad[0xc]; void (*f)(s32); } Vt;
typedef struct { u8 pad[0x3dd0]; s32 f3dd0; u8 pad2[0x9db8 - 0x3dd4]; u8 f9db8[0xc000 + 0x90c - 0x9db8]; Vt *vt; u8 pad3[0x30]; s32 *f940; } G;
extern G *Battle_GetContext(void);
extern void MI_CpuFill8(void *, s32, s32);
extern void MI_CpuCopy8(void *, void *, s32);
extern void ClanPub_CopySlotEvaluationCodes(s32 *, u8 *, s32);
extern s32 UnitActor_AreAllQueuesEmpty(u8 *);
extern void UnitActor_QueueFadeByUnit(s32, s32, s32);
extern void MenuGraphics_SetUnitStripEntryFlag(s32, s32);
extern s32 UnitActor_FindByUnit(u8 *, s32);
extern void UnitActor_Release(u8 *, s32);
extern void Unit_RemoveFromBattle(s32);
extern void Battle_GetEntrySlotFormationPosition(s32, u8 *, u8 *);
extern void Unit_PlaceInBattle(s32, u32, u32, s32);
extern s32 UnitActor_GetOrCreateDefault(u8 *, s32);
extern void UnitActor_SetVisible(s32, s32);
extern void UnitActor_SetAlpha(s32, s32);
extern void UnitActor_ConfigureWorkingEntryAnimationByUnit(s32, u32, s32, s32);
extern void Battle_ApplyWorkingEntryAnimations(s32, s32);
#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#pragma opt_common_subs off
void Battle_ReplaceWorkingEntrySlotUnits(void)
{
    u32 fl[6];
    u8 b2[6];
    u8 pr[2];
    s32 i;
    s32 *g;
    s32 x1;
    s32 x3;
    s32 x4;
    s32 r;
    MI_CpuFill8(fl, 0, 0x18);
    ClanPub_CopySlotEvaluationCodes(Battle_GetContext()->f940 + 6, b2, 6);
    g = Battle_GetContext()->f940;
    i = 0;
    goto c1;
b1: x1 = g[i];
    if (x1 != 0 && x1 != *(s32 *)((u8 *)Battle_GetContext()->f940 + i * 4 + 0x18)) {
        UnitActor_QueueFadeByUnit(x1, 16, 1);
        MenuGraphics_SetUnitStripEntryFlag(g[i], 0);
        fl[i] = 1;
    }
    i++;
c1: if ((u32)i < 6) goto b1;
    goto c2;
b2: Battle_GetContext()->vt->f(1);
c2: if (Battle_GetContext() == 0) r = 1; else r = UnitActor_AreAllQueuesEmpty(Battle_GetContext()->f9db8);
    if (r == 0) goto b2;
    g = Battle_GetContext()->f940;
    i = 0;
    goto c3;
b3: x3 = g[i];
    if (x3 != 0 && fl[i] != 0) {
        x3 = UnitActor_FindByUnit(Battle_GetContext()->f9db8, x3);
        UnitActor_Release(Battle_GetContext()->f9db8, x3);
        Unit_RemoveFromBattle(g[i]);
    }
    i++;
c3: if ((u32)i < 6) goto b3;
    g = Battle_GetContext()->f940 + 6;
    i = 0;
    goto c4;
b4: if (g[i] != 0 && (fl[i] != 0 || g[i] != Battle_GetContext()->f940[i])) {
        Battle_GetEntrySlotFormationPosition(i, &pr[1], &pr[0]);
        Unit_PlaceInBattle(g[i], pr[1], pr[0], 0);
        x4 = UnitActor_GetOrCreateDefault(Battle_GetContext()->f9db8, g[i]);
        UnitActor_SetVisible(x4, 1);
        UnitActor_SetAlpha(x4, 0);
        UnitActor_ConfigureWorkingEntryAnimationByUnit(g[i], b2[i], i == 0, 1);
    }
    i++;
c4: if ((u32)i < 6) goto b4;
    Battle_ApplyWorkingEntryAnimations(1, 1);
    i = 0;
    goto c5;
b5: UnitActor_QueueFadeByUnit(*(s32 *)((u8 *)Battle_GetContext()->f940 + i * 4 + 0x18), 16, 0);
    i++;
c5: if ((u32)i < 6) goto b5;
    goto c6;
b6: Battle_GetContext()->vt->f(1);
c6: if (Battle_GetContext() == 0) r = 1; else r = UnitActor_AreAllQueuesEmpty(Battle_GetContext()->f9db8);
    if (r == 0) goto b6;
    {
        G *a = Battle_GetContext();
        G *b = Battle_GetContext();
        MI_CpuCopy8(a->f940 + 6, b->f940, 0x18);
    }
}
