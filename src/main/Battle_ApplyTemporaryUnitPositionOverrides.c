#include "types.h"
#pragma opt_strength_reduction off
#pragma opt_propagation off
#pragma opt_common_subs off
typedef struct {
    u32 f0, f4, f8;
    u16 f0c, f0e;
    u8 f10, f11, f12, f13;
    u32 f14;
    u32 on : 1;
    u32 b1 : 1;
    u32 b2 : 1;
    u32 b3 : 1;
    u32 b4 : 1;
} L;
typedef struct { u8 pad[0x20]; u32 pad2 : 11; u32 fl : 1; } H;
typedef struct N { struct N *next; struct N *prev; s32 f8; u32 pad2; u32 f10; u32 f14; u8 f18, f19, f1a, f1b; } N;
typedef struct { N rows[6]; N *list; } Sf;
extern void MI_CpuFill8(void *, u32, u32);
extern H *AbilityData_GetRecord(u32);
extern u32 Unit_GetBattleSlotProperty(u32, u32);
extern u32 Unit_FindAtTile(u32, u32);
extern s32 Unit_TestFlag(u32, u32);
extern s32 Battle_CalculateAbilityEffectResults(void *, void *);
extern u32 BattleResult_GetOutcomeFlags(void *, s32);
extern u32 Unit_GetReciprocalFlagRelationPartner(u32);
extern N *Battle_FindUnusedUnitPositionOverrideRecord(void *);
extern N *List_Append(N *, N *);
extern u8 *Unit_GetProperty(u32, u32);

void Battle_ApplyTemporaryUnitPositionOverrides(u32 self, Sf *out_, u32 r7_, u8 *r6_, s32 n, u16 h)
{
    u8 buf[0xb0];
    L l;
    u32 r9;
    u32 r4;
    s32 i;
    u8 *r6 = r6_;
    u32 r7 = r7_;
    Sf *out = out_;
    u32 r10;
    N *e;
    u8 v8;
    u8 v4;
    s32 r;
    u32 fl;
    u8 *q;

    MI_CpuFill8(out, 0, 0xac);
    if (AbilityData_GetRecord(h)->fl == 0) return;
    v8 = (u8)Unit_GetBattleSlotProperty(r7, 0x2e);
    v4 = (u8)Unit_GetBattleSlotProperty(r7, 0x2f);
    i = 0;
    goto cond;
body:
    r4 = Unit_FindAtTile(r6[i * 2], (r6 + i * 2)[1]);
    if (r4 == 0) goto next;
    if (Unit_TestFlag(r4, 0x14) == 0) goto next;
    r10 = (r6 + i * 2)[1];
    r9 = r6[i * 2];
    MI_CpuFill8(&l, 0, 0x1c);
    l.f0 = self;
    l.on = 1;
    l.b1 = 0;
    l.b2 = 0;
    l.b3 = 0;
    l.f12 = r9;
    l.f13 = r10;
    l.f4 = r7;
    l.f8 = r4;
    l.f0c = h;
    l.f10 = v8;
    l.b4 = 0;
    l.f11 = v4;
    l.f14 = 0x1000;
    l.f0e = h;
    MI_CpuFill8(buf, 0, 0xb0);
    r = Battle_CalculateAbilityEffectResults(buf, &l);
    if (r == 0) goto next;
    fl = BattleResult_GetOutcomeFlags(buf, r);
    r9 = fl & 7;
    if ((fl & 0x40) == 0) {
        if (r9 == 2 || r9 == 0) goto next;
    }
    r10 = Unit_GetReciprocalFlagRelationPartner(r4);
    if (r10 == r7) goto next;
    e = Battle_FindUnusedUnitPositionOverrideRecord(out);
    if (e == 0) goto next;
    e->f8++;
    out->list = List_Append(out->list, e);
    e->f10 = r4;
    e->f14 = r10;
    e->f18 = Unit_GetBattleSlotProperty(r4, 0x2e);
    e->f19 = Unit_GetBattleSlotProperty(r4, 0x2f);
    e->f1a = Unit_GetBattleSlotProperty(r10, 0x2e);
    e->f1b = Unit_GetBattleSlotProperty(r10, 0x2f);
    q = Unit_GetProperty(r4, 1);
    q[8] = 0xff;
    q[9] = 0xff;
    q = Unit_GetProperty(r10, 1);
    q[8] = e->f18;
    q[9] = e->f19;
next:
    i++;
cond:
    if (i < n) goto body;
}
