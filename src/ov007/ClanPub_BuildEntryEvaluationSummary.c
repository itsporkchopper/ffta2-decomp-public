#pragma opt_lifetimes off
#include "types.h"

extern u8 *func_020cb288(u32 id);
extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern u32 ClanPub_CalculateAverageSlotGrowthStage(u8 *e);
extern BOOL func_ov007_02133120(u16 *p, s32 a, s32 lim);
extern u32 _ffltu(u32 v);
extern u32 _fdiv(u32 a, u32 b);
extern u32 func_ov007_021334e8(u32 a, u32 id, s32 flag);
extern u32 _fflt(s32 v);
extern u32 _fmul(u32 a, u32 b);
extern u32 _fadd(u32 a, u32 b);
extern u32 _ffixu(u32 a);
extern u32 Unit_GetProperty(u32 a, u32 b);
extern u16 func_ov007_0213300c(u8 *a, u8 *b);
extern s32 _ffix(u32 a);
extern u32 gClanPubSlotContributionWeights[];

typedef struct Item {
    u8 pad[0x3a];
    u8 f0 : 1;
    u8 f1 : 1;
    u8 rest[1];
} Item;

#pragma opt_strength_reduction off
void ClanPub_BuildEntryEvaluationSummary(u8 *out, u32 id, u8 *ent, Item *arr, u8 cnt)
{
    u8 *p;
    s32 i;
    s32 flag;
    u32 a;
    u32 sum;
    u32 v;
    u8 *e;
    p = func_020cb288(id);
    MI_CpuFill8(out, 0, 6);
    out[2] = func_ov007_02133120((u16 *)(ent + 0x4c), *(u16 *)(ent + 0x4a), ClanPub_CalculateAverageSlotGrowthStage(ent)) ? 2 : 4;
    flag = 0;
    if (arr != 0 && cnt != 0) {
        i = 0;
        goto c1;
b1:
        if (arr[i].f1 == 0) {
            flag = 1;
            goto done1;
        }
        i++;
c1:
        if (i < cnt) goto b1;
done1:;
    }
    i = sum = 0;
    goto c2;
b2:
    {
        e = ent + i * 12;
        v = *(u32 *)e;
        if (v != 0) {
            a = _fdiv(_ffltu(ent[0x48]), _ffltu(ent[0x49]));
            a = _fmul(a, _fflt(func_ov007_021334e8(v, id, i == 0)));
            a = _fmul(a, gClanPubSlotContributionWeights[e[0xb]]);
            sum = _fadd(sum, a);
        }
    }
    i++;
c2:
    if (i < 6) goto b2;
    *(u16 *)out = _ffixu(_fdiv(sum, _ffltu(ent[0x48])));
    if (*(u32 *)ent != 0) {
        *(u16 *)out += Unit_GetProperty(*(u32 *)ent, 0x10);
    }
    out[3] = 0;
    if (flag != 0) {
        s32 t = _ffix(_fdiv(_fflt(p[2] * func_ov007_0213300c(p, (u8 *)1)), 0x42c80000));
        if (*(u16 *)out >= t) {
            out[3] = 2;
        } else {
            out[3] = 4;
        }
    }
    switch (out[2]) {
    case 3:
        if (out[3] == 4) {
            out[4] = 6;
        } else {
            out[4] = 3;
        }
        break;
    case 2:
        if (out[3] == 4) {
            out[4] = 6;
        } else {
            out[4] = 2;
        }
        break;
    case 4:
    default:
        if (out[3] == 2) {
            out[4] = 5;
        } else {
            out[4] = 4;
        }
        break;
    }
}
#pragma opt_strength_reduction reset
#pragma opt_lifetimes reset
