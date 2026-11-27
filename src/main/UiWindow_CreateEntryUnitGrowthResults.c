#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#include "types.h"
typedef struct { s32 b0 : 1; s32 rest : 31; } Fs;
typedef struct { u32 b0 : 1; u32 b1 : 1; u32 rest : 30; } Fu;
typedef struct {
    u32 f0;
    u8 b4;
    u8 b5;
    u8 b6;
    u8 b7;
    u16 h8;
    u16 pada;
    Fu fc;
    u32 f10;
} St;
typedef struct { u8 pad[4]; u8 b4; } Id;
typedef struct { u8 pad[0xc]; u8 bc; u8 pad2[0xf]; u8 b1c; } Cd;
typedef struct {
    u8 pad[0x1c];
    s16 h1c;
    s16 h1e;
    u16 h20;
    u16 h22;
} Q;
typedef struct {
    u8 pad[0x80];
    u16 h80;
    u8 pad82[2];
    u8 b84;
    u8 b85;
    u8 b86;
    u8 pad87[5];
    Fs f8c;
    u8 pad90[4];
    Q *f94[6];
    u32 fac;
} O;
extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern s32 UnitList_CollectUnits(s32 a, s32 b, void *c, s32 d);
extern u32 UiWindow_CalculateEntryUnitGrowthGain(u32 a, u32 b, u32 c, s32 d);
extern Cd *Unit_GetProperty(void *o, u32 a);
extern u16 UiWindow_CalculateEntryUnitGrowthBonus(u32 a, void *b);
extern s32 SaveData_GetByteVariable(u32 a);
extern void SaveData_SetByteVariable(u32 a, u32 b);
extern Q *UiWindow_CreateUnitGrowthResult(St *s);
static inline BOOL fl8(u32 id)
{
    return ((u32)Unit_GetProperty((void *)id, 8) & 0x800) != 0;
}
void UiWindow_CreateEntryUnitGrowthResults(O *o)
{
    St st[6];
    u32 arr1[6];
    u32 arr0[6];
    u32 x;
    Cd *c;
    Q *q;
    u32 id;
    u32 r7;
    s32 i;
    St *p;
    s32 k;
    s32 n;
    s32 j;
    MI_CpuFill8(st, 0, 0x78);
    o->b86 = UnitList_CollectUnits(1, o->h80, arr1, 6);
    n = UnitList_CollectUnits(4, 0, arr0, 6) & 0xff;
    r7 = 0;
    i = 0;
    goto c1;
b1:
    id = arr1[i];
    p = &st[i];
    p->f0 = id;
    p->b4 = o->b86;
    p->b5 = i;
    p->b6 = o->b84;
    p->fc.b1 = o->f8c.b0;
    p->f10 = o->fac;
    p->b7 = UiWindow_CalculateEntryUnitGrowthGain(o->b85, id, o->b84, o->f8c.b0);
    c = Unit_GetProperty((void *)id, 1);
    if (c != 0) {
        p->h8 = UiWindow_CalculateEntryUnitGrowthBonus(p->b7, c);
        c->b1c = 0;
        c->bc = 0;
    }
    if (fl8(id) && (x = ((Id *)id)->b4) != 0) {
        p->h8 = p->h8 + SaveData_GetByteVariable((u16)(x + 0x194));
    }
    j = 0;
    goto c2;
b2:
    if (id == arr0[j]) {
        p->fc.b0 = 1;
        if (p->h8 > r7) r7 = p->h8;
        goto d2;
    }
    j++;
c2:
    if (j < n) goto b2;
d2:
    i++;
c1:
    if (i < o->b86) goto b1;
    k = 0x195;
    goto c3;
b3:
    SaveData_SetByteVariable((u16)k, 0);
    k++;
c3:
    if (k <= 0x195 + 0x11) goto b3;
    i = 0;
    goto c4;
b4:
    p = &st[i];
    if (((s32)(*(u32 *)&p->fc << 31) >> 31) != 0) {
        if (p->h8 < r7) *(u32 *)&p->fc &= ~1;
    }
    i++;
c4:
    if (i < o->b86) goto b4;
    i = 0;
    goto c5;
b5:
    q = UiWindow_CreateUnitGrowthResult(&st[i]);
    o->f94[i] = q;
    if (i % 2 != 0) {
        q->h1c = q->h1c + q->h20;
    }
    if (i >= 2) {
        q->h1e = q->h22 * (i / 2) + q->h1e;
    }
    i++;
c5:
    if (i < o->b86) goto b5;
}
