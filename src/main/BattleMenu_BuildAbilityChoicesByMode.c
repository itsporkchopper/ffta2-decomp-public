#include "types.h"
extern struct { u32 pad[1]; u32 f4; } gBattleMenuRetainedChoiceState;
extern u32 Msg_GetString(u32 a, s32 b, s32 c);
extern void MI_CpuFill8(void *p, s32 v, s32 n);
extern s32 Unit_TestFlagSafe(u32 a, s32 b);
extern u32 Unit_BuildFilteredLoadoutAbilityRows(s32 a, u8 *b, u32 c, void *w);
extern u32 Unit_BuildAbilityRows(s32 a, u8 *b, u32 c, void *w);
extern s32 Unit_UsesAlternateAbilityCostResource(u32 a);
extern u32 BattleSlot_GetProperty(u32 a, s32 b);
extern s32 SaveData_GetFlag(s32 a);
extern void BitArray_Set(u8 *p, s32 i, s32 v);
extern void BattleMenu_DisableEntry(void *self, s32 i);
typedef struct {
    u8 pad0[0x7c];
    u32 f7c;
    u32 f80;
    u8 pad1[0x5b0 - 0x84];
    u32 f5b0;
    u8 pad2[0x7da - 0x5b4];
    u16 h7da;
    u16 h7dc;
    u8 pad3[0x7e0 - 0x7de];
    u32 lo : 8;
} S;
typedef struct {
    u32 f0;
    u8 pad4[0x1a - 4];
    u8 f1a;
    u8 pad1b[0x20 - 0x1b];
    u32 f20;
    u8 pad24[0x2c - 0x24];
    u32 f2c;
    u8 f30;
    u8 f31;
    u8 pad32[0x34 - 0x32];
    u32 f34;
} A;
typedef struct {
    u32 b0 : 8;
    u32 b1 : 8;
    u32 b2 : 8;
    u32 f24 : 1;
    u32 f25 : 1;
} W;
typedef struct {
    u16 id;
    u8 pad[2];
    u8 v : 8;
    u8 k0 : 1;
    u8 k1 : 1;
    u8 k2 : 1;
    u8 k3 : 1;
    u8 k4 : 1;
    u8 pad2[2];
} E;
typedef struct {
    u8 pad[0x400];
    u8 f400 : 1;
} Bit;
#pragma opt_strength_reduction off
#pragma opt_common_subs off
s32 BattleMenu_BuildAbilityChoicesByMode(S *self, A *a, u8 *b, s32 mode)
{
    E *e;
    u8 *base;
    W w;
    s32 sp4;
    s32 r5;
    s32 i;
    s32 n;
    s32 md;
    s32 flag;
    u8 *s3;
    md = mode;
    base = (u8 *)self + 0x5c4;
    sp4 = Unit_TestFlagSafe(self->f7c, 0x1c);
    n = 0;
    r5 = self->h7da;
    a->f0 = n;
    flag = n;
    MI_CpuFill8(&w, 0, 4);
    w.f24 = 1;
    w.f25 = 0;
    w.b1 = 3;
    switch (md) {
    case 1:
        w.b2 = 1;
        self->lo = Unit_BuildFilteredLoadoutAbilityRows(0x40, base, self->f7c, &w);
        a->f0 = 2;
        a->f34 = Msg_GetString((u16)(gBattleMenuRetainedChoiceState.f4 + 0x3b8 + 0x800), 0, 0);
        break;
    case 0:
        w.b0 = self->f5b0;
        self->lo = Unit_BuildAbilityRows(0x40, base, self->f7c, &w);
        a->f0 = 2;
        a->f34 = Msg_GetString((u16)(self->f5b0 + 0x7d0), 0, 0);
        break;
    case 2:
        w.b2 = 0;
        self->lo = Unit_BuildFilteredLoadoutAbilityRows(0x40, base, self->f7c, &w);
        a->f0 = 2;
        a->f34 = Msg_GetString((u16)(gBattleMenuRetainedChoiceState.f4 + 0x3b8 + 0x800), 0, 0);
        break;
    }
    if (Unit_UsesAlternateAbilityCostResource(self->f7c) != 0) {
        r5 = self->h7dc;
        flag = 1;
    }
    i = 0;
    goto cond;
body:
    {
        s3 = (u8 *)self + 0x3c4;
        e = (E *)((u8 *)self + 0x1c4 + 0x400) + i;
        *(u32 *)(b + n * 4 + 4) = Msg_GetString((u16)(e->id + 0x3b8 + 0x800), 0, 0);
        *(u16 *)(b + n * 2 + 0x408) = i + 10;
        if (e->k2) {
            a->f2c = 2;
            a->f30 = 8;
            a->f31 = 0;
            {
                u32 v = e->v;
                ((Bit *)(b + 0x10c))->f400 = 1;
                *(u32 *)(b + n * 4 + 0x204) = v;
                if (v == 0) BattleMenu_DisableEntry(self, n);
            }
        }
        if (flag) {
            if (e->k4 || (e->k0 && r5 <= e->v)) BattleMenu_DisableEntry(self, n);
        } else {
            if (e->k4 || (e->k0 && r5 < e->v)) BattleMenu_DisableEntry(self, n);
        }
        if (!e->k1 && sp4 != 0) BattleMenu_DisableEntry(self, n);
        if (e->k3) {
            /* mwcc emits ARM register LSL using the low8 count bits, zero for32..255. */
            if (BattleSlot_GetProperty(self->f80, 0x38) & (1 << ((u16)e->id - 0x289))) BattleMenu_DisableEntry(self, n);
        }
        if (SaveData_GetFlag(0x33) != 0 && e->id != 0x3f) BitArray_Set(s3 + 0x400, n, 1);
        n++;
        i++;
    }
cond:
    if (i < self->lo) goto body;
    a->f20 = 0;
    a->f1a = n > 5 ? 5 : n;
    return n;
}
