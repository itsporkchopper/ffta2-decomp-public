#include "types.h"
#pragma opt_strength_reduction off
#pragma opt_propagation off
#pragma opt_lifetimes off

typedef struct {
    void *f0;
    void *f4;
    void *f8;
    u16 fc;
    u16 fe;
    u8 f10, f11, f12, f13;
    s32 f14;
    u32 a : 1;
    u32 b : 1;
    u32 c : 1;
    u32 d : 1;
    u32 e : 1;
} P;
typedef struct { u32 pad : 10; u32 b10 : 1; u32 pad2 : 1; u32 b12 : 1; } F28;
typedef struct { u32 f0; s32 f4; s32 f8; u8 pad[0x1c]; F28 f28; } E;
typedef struct { u8 pad[8]; u8 f8; u8 f9; } Q;
extern void Unit_GetTilePosition(s32 o, u8 *x, u8 *y);
extern Q *Unit_GetProperty(s32 o, s32 k);
extern s32 UnitActor_FindByUnit(void *a, s32 b);
extern s32 Unit_GetBattleSlotProperty(s32 o, s32 k);
extern void Battle_ConfigureAbilityCalculationFlags(void *pg, s32 o, s32 b, s32 c, s32 d, u16 e);
extern void MI_CpuFill8(void *p, s32 v, s32 n);
extern s32 Battle_CalculateAbilityEffectResults(void *buf, void *p);
s32 Battle_CalculateAbilityTargetPreview(u8 *pg, u16 k, s32 obj, s32 obj2, s16 *p5, s16 *p6, u8 p7, u8 p8, s32 p9, s32 buf, s32 cnt)
{
    u8 coords[4];
    P m;
    s32 i;
    u8 u25;
    s8 t25;
    s32 acc;
    s32 n;
    s32 off;
    u8 u24;
    s32 v;
    E *e;
    Q *q;
    u8 t24;
    u8 t27;
    u8 u27;
    P m2;
    s32 found;
    u8 s18;
    u8 s14;
    u8 t26;
    u8 u26;
    s32 sz;
    *p6 = 0;
    *p5 = 0;
    if (k == 0x15f) {
        *p6 = 0x2710;
        *p5 = 0xff;
        return 0;
    }
    Unit_GetTilePosition(obj, &coords[3], &coords[2]);
    q = Unit_GetProperty(obj, 1);
    if (UnitActor_FindByUnit(pg + 0x1b8 + 0x9c00, obj2) != 0) {
        Unit_GetTilePosition(obj2, &coords[1], &coords[0]);
    } else {
        coords[1] = p7;
        coords[0] = p8;
    }
    s18 = Unit_GetBattleSlotProperty(obj, 0x2e);
    s14 = Unit_GetBattleSlotProperty(obj, 0x2f);
    q->f8 = coords[3];
    q->f9 = coords[2];
    Battle_ConfigureAbilityCalculationFlags(pg, obj, p9, 0, 0, k);
    sz = (s32)((u32)cnt * 0x2cu);
    MI_CpuFill8((void *)buf, 0, sz);
    t25 = coords[1];
    t24 = coords[0];
    t26 = coords[2];
    t27 = coords[3];
    MI_CpuFill8(&m, 0, 0x1c);
    m.f0 = pg;
    m.f4 = (void *)obj;
    m.f8 = (void *)obj2;
    m.fc = k;
    m.f10 = t27;
    m.f11 = t26;
    m.f12 = t25;
    m.f13 = t24;
    m.f14 = 0x1000;
    m.a = 1;
    m.b = (p9 == 0);
    m.c = 0;
    m.d = 0;
    m.fe = k;
    m.e = 0;
    n = Battle_CalculateAbilityEffectResults((void *)buf, &m);
    *p5 = 0;
    i = 0;
    goto c1;
b1: v = *(s32 *)(buf + 4 + i * 0x2c);
    i++;
    if (v > *p5) *p5 = v;
c1: if (i < n) goto b1;
    acc = 0;
    found = 0;
    *p6 = 0;
    i = 0;
    goto c2;
b2: off = i * 0x2c;
    e = (E *)(buf + off);
    acc |= *(u32 *)(buf + off);
    if (e->f28.b10) found = 1;
    if (*(u32 *)(buf + off) & 0xc) {
        if (*p6 == 0) *p6 = *(s32 *)((u8 *)buf + off + 8);
        if (e->f28.b12) { s16 old = *p6; s16 neg = -1; *p6 = old * neg; }
        goto d2;
    }
    i++;
c2: if (i < n) goto b2;
d2:
    if ((acc & 0xc) == 0) *p6 = 0x2711;
    i = 0;
    goto c3;
b3: if (*(u32 *)(buf + i * 0x2c) & 0x100) {
        *p6 = 0x2710;
        *p5 = 0xff;
    }
    i++;
c3: if (i < n) goto b3;
    q->f8 = s18;
    q->f9 = s14;
    Battle_ConfigureAbilityCalculationFlags(pg, obj, p9, 0, 0, k);
    MI_CpuFill8((void *)buf, 0, sz);
    u24 = coords[0];
    u25 = coords[1];
    u26 = coords[2];
    u27 = coords[3];
    MI_CpuFill8(&m2, 0, 0x1c);
    m2.f0 = pg;
    m2.f4 = (void *)obj;
    m2.f8 = (void *)obj2;
    m2.fc = k;
    m2.fe = k;
    m2.f10 = u27;
    m2.f11 = u26;
    m2.f12 = u25;
    m2.f13 = u24;
    m2.f14 = 0x1000;
    m2.a = 1;
    m2.b = 0;
    m2.c = 0;
    m2.d = 0;
    m2.e = 0;
    n = Battle_CalculateAbilityEffectResults((void *)buf, &m2);
    i = 0;
    goto c4;
b4: ((E *)(buf + i * 0x2c))->f28.b10 = found;
    i++;
c4: if (i < n) goto b4;
    return n;
}
