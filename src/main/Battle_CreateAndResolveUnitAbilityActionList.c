#include "types.h"
typedef struct { u8 pad[0xc90c]; struct { u8 pad[0xc]; void (*f)(s32); } *vt; u8 pad2[0xc]; u32 f91c; } G;
typedef struct {
    u8 a;
    u8 b;
    u16 f0 : 1;
    u16 f1 : 1;
    u16 pad : 13;
    u16 f15 : 1;
    u8 pad2[8];
    u32 c;
    u32 d;
    u8 pad3[0x1c - 0x14];
} T;
extern void MI_CpuFill8(void *, u32, u32);
extern G *Battle_GetContext(void);
extern u8 Unit_GetBattleSlotProperty(s32, s32);
extern u32 Battle_CreateActionList(void);
extern void func_0208328c(s32);
extern void Battle_ResolveActionSequence(u32, void *, void *, s32, s32, s32, s32, s32);
extern u8 *Battle_GetActionResultList(u32);
void Battle_CreateAndResolveUnitAbilityActionList(s32 a, s32 b, s32 c, u8 d)
{
    T t;
    MI_CpuFill8(&t, 0, 0x1c);
    t.f0 = 0;
    t.a = Unit_GetBattleSlotProperty(a, 0x2e);
    t.b = Unit_GetBattleSlotProperty(a, 0x2f);
    t.c = b;
    t.d = c;
    t.f15 = 1;
    t.f1 = 1;
    {
        G *g = Battle_GetContext();
        g->f91c = Battle_CreateActionList();
    }
    func_0208328c(1);
    {
        G *g1 = Battle_GetContext();
        G *g2 = Battle_GetContext();
        Battle_ResolveActionSequence(g1->f91c, g2, &t, 1, a, t.a, t.b, 0);
    }
    Battle_GetActionResultList(Battle_GetContext()->f91c)[0x35] = d;
    func_0208328c(0);
    Battle_GetContext()->vt->f(1);
}
