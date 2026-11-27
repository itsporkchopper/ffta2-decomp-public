#include "types.h"
#pragma opt_strength_reduction off
#pragma opt_propagation off
#pragma opt_loop_invariants off
extern s32 Unit_TestFlag(u32 id, u32 k);
extern s32 Battle_FindUnitFollowupAction(u32 a, u32 id);
extern s32 abs(s32 a);
extern s32 BattleResult_UsesBasicAttackResourceRecovery(u32 a, u32 b);
extern s16 BattleCalc_CallFunction(void *p, u32 a, u32 b, const void *c, u32 d, u32 e, u32 f, u32 g, u32 h);
extern void MI_CpuCopy8(void *d, void *s, u32 n);
extern u32 BattleResult_GetOutcomeFlags(void *a, s32 n);
typedef struct { u8 pad[0x20]; u32 b0 : 2; u32 b2 : 1; } CB;
extern CB *AbilityData_GetRecord(u32 a);
extern s32 Unit_GetDataProperty(u32 id, u32 k);
extern s32 BattleScript_CallUnitPresentationFallbackHook(void *p, u32 a, u32 id, u32 b);
extern const u8 gBattleResultFirstValueChannelOperationArgumentFormat[];
extern const u8 gBattleResultSecondValueChannelOperationArgumentFormat[];

typedef struct { u8 b0c; u8 b0d; s16 v; } A;
typedef struct {
    u32 w0;
    u32 w4;
    u32 w8;
    u32 wc;
    u32 w10[3];
    u32 w1c[3];
    struct { u32 pad0 : 4; u32 b4 : 1; u32 pad5 : 5; u32 b10 : 1; u32 b11 : 1; } w28;
} E;
typedef struct { u16 idx : 8; u16 hi : 8; } IX;
typedef struct {
    u32 w0;
    u16 h4;
    u16 h6;
    u16 h8;
    u16 ha;
    A a[4];
    u32 w1c[3];
    u32 w28[3];
} O;

void BattleResult_BuildUnitPresentation(u8 *g, O *out, E *arr, s32 count, u16 a5, u16 a6, u32 a7, u32 a8, u32 a9, u32 id, u16 a11, u32 a12, u16 a13, u32 a14, u32 a15)
{
    s32 i;
    s32 j;
    s32 neg;
    s32 flagC;
    s32 flagB;
    s32 flagA = 0;
    E *e;
    u32 r4;
    CB *p;
    s32 k;
    u32 m;

    if (Unit_TestFlag(id, 0x18) != 0 || Unit_TestFlag(id, 9) != 0) flagA = 1;
    i = 0;
    flagB = 0;
    flagC = 1;
    if (a8 != 0) {
        j = 0;
        goto c1;
    b1:
        if (*(u32 *)((u8 *)arr + j * 0x2c) & 0x2000) {
            i = j;
            goto cond;
        }
        j++;
    c1:
        if (j < count) goto b1;
    }
    goto cond;
body:
    e = &arr[i];
    if (a8 == 0) {
        if (e->w0 & 0x2000) goto done;
    }
    out->ha = 0xff;
    out->w0 = out->w0 | e->w0;
    neg = 0;
    if (e->w28.b10) {
        if (Battle_FindUnitFollowupAction(a14, id) == 0) out->h8 |= 0x400;
    }
    flagB = flagB | e->w28.b11;
    if (a7 == 0) {
        if (e->w28.b4) goto next;
    } else {
        if (e->w28.b4 == 0) goto next;
    }
    if ((e->w0 & ~0x2000) == 0) goto next;
    flagC = 0;
    if (e->w0 & 4) out->h4 |= 9;
    if (e->w0 & 8) out->h4 |= 0x11;
    if (e->w0 & 0x8000) {
        flagA = 1;
        out->h4 |= 0x4000;
    }
    if (e->w0 & 0x4000) out->h4 |= 0x8000;
    if (e->w0 & 0xc) {
        out->a[((IX *)&out->h8)->idx].v = e->w8;
        if (e->w0 & 1) out->a[((IX *)&out->h8)->idx].b0d = 1;
        else out->a[((IX *)&out->h8)->idx].b0d = 2;
        if ((e->w0 & 4) && (e->w0 & 8)) out->a[((IX *)&out->h8)->idx].b0c = 2;
        else if (e->w0 & 4) out->a[((IX *)&out->h8)->idx].b0c = 1;
        else if (e->w0 & 8) out->a[((IX *)&out->h8)->idx].b0c = 2;
        k = ((IX *)&out->h8)->idx;
        if (out->a[k].v < 0) neg = 1;
        if (neg != 0) {
            switch (out->a[k].b0d) {
            case 1: out->a[k].b0d = 2; break;
            case 2: out->a[k].b0d = 1; break;
            }
            k = ((IX *)&out->h8)->idx;
            out->a[k].v = abs(out->a[k].v);
        }
        if (a13 == 0 && a9 != 0 && BattleResult_UsesBasicAttackResourceRecovery(a12, a11) != 0) {
            if (e->w0 & 4) {
                BattleCalc_CallFunction(g + 0x6c + 0xc400, 0, 0x11, gBattleResultFirstValueChannelOperationArgumentFormat, id, a9, 0x31f, 0, abs(out->a[((IX *)&out->h8)->idx].v));
                out->h8 |= 0x200;
            }
            if (e->w0 & 8) {
                BattleCalc_CallFunction(g + 0x6c + 0xc400, 0, 0x12, gBattleResultSecondValueChannelOperationArgumentFormat, id, a9, 0x31f, 0, abs(out->a[((IX *)&out->h8)->idx].v));
                out->h8 |= 0x200;
            }
        }
        ((IX *)&out->h8)->idx = ((IX *)&out->h8)->idx + 1;
    }
    if (e->w0 & 1) out->h4 |= 2;
    if (e->w0 & 2) out->h4 |= 4;
    if (e->w0 & 0x20) out->h4 |= 0x40;
    if (e->w0 & 0x200) out->h4 |= 0x1000;
    if (e->w0 & 0x400) out->h4 |= 0x800;
    if (e->w0 & 0x800) out->h4 |= 0x2000;
    if (e->w0 & 0x20) out->h4 |= 0x20;
    if (i == 0) {
        MI_CpuCopy8(e->w1c, out->w28, 0xc);
        MI_CpuCopy8(e->w10, out->w1c, 0xc);
    } else {
        m = 0;
        goto m1;
    mb1:
        out->w28[m] |= e->w1c[m];
        m++;
    m1:
        if (m < 3) goto mb1;
        m = 0;
        goto m2;
    mb2:
        out->w1c[m] |= e->w10[m];
        m++;
    m2:
        if (m < 3) goto mb2;
    }
next:
    i++;
cond:
    if (i < count) goto body;
done:
    out->ha = a5;
    r4 = BattleResult_GetOutcomeFlags(arr, count);
    switch (a5 < 0xff) {
    default:
        p = AbilityData_GetRecord(a12);
        switch (r4 & 7) {
        case 2:
            if (r4 & 8) {
                out->ha = 0x18;
                if (r4 & 0x40) out->ha = 3;
            }
            if (p->b2 == 0) {
                if (Unit_GetDataProperty(id, 0x8b) != 0) {
                    if (out->ha == 0x13) out->ha = 0x18;
                }
            }
            if (a12 >= 0x289 && a12 <= 0x289 + 0xc) out->ha = 0x18;
            break;
        case 1:
            if ((r4 & 8) == 0) out->ha = 0x13;
            break;
        }
        if (flagA != 0) out->ha = 0xff;
            break;
    case 0:
        break;
    }
    if (flagC == 0) return;
    out->h4 |= 0x80;
    out->ha = a6;
    if (flagB != 0) out->ha = 0x17;
    if (a15 != 0) {
        if (BattleScript_CallUnitPresentationFallbackHook(g + 0x94 + 0xc400, a9, id, a12) != 0) {
            *(u32 *)(g + 0xc930) |= 8;
        }
    }
}
