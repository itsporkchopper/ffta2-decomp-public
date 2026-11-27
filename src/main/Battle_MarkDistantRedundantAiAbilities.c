#include "types.h"

typedef struct { u8 pad[0x10]; u16 f10; u8 pad2[6]; u8 f18; u8 f19; u8 f1a; u8 pad3; } En;
typedef struct { u8 pad[6]; s16 n; En e[1]; } L;
typedef struct { u8 pad[4]; u8 f4; u8 f5; u8 pad2[0x78]; u16 f7e; } S;
extern void UnitList_BuildFilteredSortedBattleUnits(S *, s32, s32);
extern void *UnitList_GetFilteredBattleUnitAtIndex(S *, s32);
extern L *Battle_GetCurrentAiAbilityList(S *);
extern s32 Unit_GetBattleSlotProperty(void *, s32);
extern s32 Ability_PassesAiFilterModeOne(u32);
extern s32 Ability_PassesAiFilterModeFour(u32);
extern s32 Ability_PassesAiFilterModeThree(u32);
extern s32 abs(s32);

#pragma opt_strength_reduction off
#pragma opt_lifetimes off
void Battle_MarkDistantRedundantAiAbilities(S *s)
{
    En *e;
    s32 i;
    s32 ca;
    s32 cb;
    L *l;
    void *oa;
    void *ob;
    s32 ax, ay, bx, by;
    if (s->f7e != 0xff) return;
    UnitList_BuildFilteredSortedBattleUnits(s, 1, 0);
    oa = UnitList_GetFilteredBattleUnitAtIndex(s, 0);
    UnitList_BuildFilteredSortedBattleUnits(s, 2, 0);
    ob = UnitList_GetFilteredBattleUnitAtIndex(s, 0);
    l = Battle_GetCurrentAiAbilityList(s);
    ca = 0;
    cb = 0;
    if (oa != 0) {
        ax = Unit_GetBattleSlotProperty(oa, 0x2e) & 0xff;
        ay = Unit_GetBattleSlotProperty(oa, 0x2f) & 0xff;
    }
    if (ob != 0) {
        bx = Unit_GetBattleSlotProperty(ob, 0x2e) & 0xff;
        by = Unit_GetBattleSlotProperty(ob, 0x2f) & 0xff;
    }
    i = 0;
    goto c1;
b1:
    {
        e = &l->e[i];
        if (e->f10 == 0x31f) goto n1;
        if (Ability_PassesAiFilterModeOne(e->f10) != 0 || Ability_PassesAiFilterModeFour(e->f10) != 0) {
            cb++;
        } else if (Ability_PassesAiFilterModeThree(e->f10) != 0) {
            ca++;
        }
    }
n1:
    i++;
c1:
    if (i < l->n) goto b1;
    i = 0;
    goto c2;
b2:
    {
        e = &l->e[i];
        if (e->f10 == 0x31f) goto n2;
        if (Ability_PassesAiFilterModeOne(e->f10) != 0 || Ability_PassesAiFilterModeFour(e->f10) != 0) {
            if (ob != 0 && cb > 1) {
                if (abs(bx - s->f4) + abs(by - s->f5) > e->f18) {
                    e->f19 = 1;
                    e->f1a = 1;
                    cb--;
                }
            }
        } else if (Ability_PassesAiFilterModeThree(e->f10) != 0 && oa != 0) {
            if (ca > 1) {
                if (abs(ax - s->f4) + abs(ay - s->f5) > e->f18) {
                    e->f19 = 1;
                    e->f1a = 1;
                    cb--;
                }
            }
        }
    }
n2:
    i++;
c2:
    if (i < l->n) goto b2;
}
