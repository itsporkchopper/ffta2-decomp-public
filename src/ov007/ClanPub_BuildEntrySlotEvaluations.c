#include "types.h"

extern u8 *func_020cb288(u32 id);
extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern void func_ov007_02133098(u8 *out, u32 id);
extern u8 func_ov007_02133530(u32 a, u32 id);
extern u32 func_ov007_0213357c(u32 a, u32 id);
extern u8 func_ov007_021335e8(u32 a);
extern BOOL func_ov007_021335f8(u8 *r, u8 *q);
extern BOOL func_ov007_02133624(u8 *r, u32 id);
extern u8 func_ov007_021336ac(u32 a);
extern u8 func_ov007_021336bc(u32 a, u32 id);
extern u32 _ffltu(u32 a);
extern u32 _fmul(u32 a, u32 b);
extern u32 _fadd(u32 a, u32 b);
extern u32 _fdiv(u32 a, u32 b);
extern u32 _ffixu(u32 a);
extern u32 Unit_GetProperty(u32 a, u32 b);
extern u16 func_ov007_0213300c(u8 *a, u32 b);
extern s32 ClanPub_CalculateAdjustedGrowthStage(u32 a, u32 id, s32 flag);
extern u32 gClanPubSlotEvaluationWeights[];
extern u8 gClanPubSlotEvaluationThresholds[];

#pragma opt_strength_reduction off
void ClanPub_BuildEntrySlotEvaluations(u8 *r, u32 id, u32 *ptrs, u32 cnt)
{
    u8 *p = func_020cb288(id);
    u32 sum = 0;
    u8 n = 0;
    u8 *e;
    u32 row;
    s32 i;
    s32 t, d, k, x, y, idx;
    BOOL a, b;
    if (cnt == 0) {
        return;
    }
    MI_CpuFill8(r, 0, 0x54);
    func_ov007_02133098(r + 0x4c, id);
    *(u32 *)r = ptrs[0];
    if (*(u32 *)r != 0) {
        r[8] = func_ov007_02133530(*(u32 *)r, id);
        *(u32 *)(r + 4) = func_ov007_0213357c(*(u32 *)r, id);
        r[9] = func_ov007_021335e8(*(u32 *)r);
        a = func_ov007_021335f8(r, r + 0x4c);
        b = func_ov007_02133624(r, id);
        if (a != 0 && b != 0) {
            r[0xb] = 0;
        } else if (a != 0 || b != 0) {
            r[0xb] = 1;
        } else {
            r[0xb] = 2;
        }
        sum = _fmul(_ffltu(r[8]), gClanPubSlotEvaluationWeights[r[0xb]]);
        n++;
    }
    i = 1;
    goto cond;
body:
    {
        e = r + i * 12;
        *(u32 *)e = ptrs[i];
        if (*(u32 *)e == 0) {
            goto next;
        }
        e[0xa] = func_ov007_021336ac(*(u32 *)e);
        e[8] = func_ov007_021336bc(*(u32 *)e, id);
        e[0xb] = 1;
        if (*(u32 *)r == 0) {
            goto next;
        }
        t = r[9] - e[0xa];
        if (t < 0) {
            t = -t;
        }
        k = Unit_GetProperty(*(u32 *)r, 0x10);
        t -= k / 2;
        if (t < 0) {
            t = 0;
        }
        if (t >= 3) {
            e[0xb] = 3;
        } else {
            y = r[8] - e[8];
            if (y < 0) {
                y = -y;
            }
            d = y / 10;
            x = p[2] * func_ov007_0213300c(p, 1) / 100;
            y = ClanPub_CalculateAdjustedGrowthStage(*(u32 *)e, id, 0);
            if (x - y > 0) {
                d += x - y;
            }
            row = (u32)gClanPubSlotEvaluationThresholds + t * 4;
            idx = 3;
            goto wc;
wb:
            if (d > *(u8 *)(idx + row)) {
                goto wd;
            }
            idx--;
wc:
            if (idx >= 0) goto wb;
wd:
            if (idx < 0) {
                idx = 0;
            }
            e[0xb] = idx;
        }
        sum = _fadd(sum, _fmul(_ffltu(e[8]), gClanPubSlotEvaluationWeights[e[0xb]]));
        n++;
    }
next:
    i++;
cond:
    if (i < 6) goto body;
    r[0x48] = n;
    r[0x49] = p[0x29];
    if (n == 0) {
        return;
    }
    *(u16 *)(r + 0x4a) = _ffixu(_fdiv(sum, _ffltu(n)));
}
#pragma opt_strength_reduction reset
