#include "types.h"

typedef struct {
    u8 pad0;
    u8 b1;
    u8 pad2[0x3a - 2];
    u8 p0 : 1;
    u8 f1 : 1;
    u8 f2 : 1;
    u8 pad3b[0x3c - 0x3b];
} Q;

extern Q *ResourceLoad_GetEntryTemplateData(void);
extern s32 EventScript_GetEntryDataHeaderValue(s32 a);
extern s32 EventScript_IsUnitTypeExcludedFromRandomPlacement(s32 a);
extern u32 Rand_NextU32(s32 a);

#pragma opt_strength_reduction off
#pragma opt_lifetimes off
u32 EventScript_ResolvePlacementTemplateIndex(u32 a)
{
    Q *q;
    s32 n;
    s32 i;
    s32 k;
    u32 cnt;
    Q *e;

    q = ResourceLoad_GetEntryTemplateData();
    n = EventScript_GetEntryDataHeaderValue(2);
    if (a == 0x7f) goto c7f;
    if (a != 0x80) goto end;
    if (q == 0) { a = 0xff; goto end; }
    a = 0xff;
    cnt = 0;
    i = 0;
    goto cond1;
body1:
    e = q + i;
    if (e->f1 == 0) {
        if (EventScript_IsUnitTypeExcludedFromRandomPlacement(e->b1) == 0) {
            cnt++;
        }
    }
    i++;
cond1:
    if (i < n) goto body1;
    cnt = Rand_NextU32(0) % cnt;
    k = 0;
    i = 0;
    goto cond2;
body2:
    e = q + i;
    if (e->f1 == 0) {
        if (EventScript_IsUnitTypeExcludedFromRandomPlacement(e->b1) == 0) {
            if (k == cnt) {
                a = (u8)i;
                goto end;
            }
            k++;
        }
    }
    i++;
cond2:
    if (i < n) goto body2;
    a = a;
    goto end;
c7f:
    if (q == 0) { a = 0xff; goto end; }
    a = 0xff;
    cnt = 0;
    i = 0;
    goto cond3;
body3:
    e = q + i;
    if (e->f2 != 0) {
        if (e->f1 == 0) {
            if (EventScript_IsUnitTypeExcludedFromRandomPlacement(e->b1) == 0) {
                cnt++;
            }
        }
    }
    i++;
cond3:
    if (i < n) goto body3;
    cnt = Rand_NextU32(0) % cnt;
    k = 0;
    i = 0;
    goto cond4;
body4:
    e = q + i;
    if (e->f2 != 0) {
        if (e->f1 == 0) {
            if (EventScript_IsUnitTypeExcludedFromRandomPlacement(e->b1) == 0) {
                if (k == cnt) {
                    a = (u8)i;
                    goto end;
                }
                k++;
            }
        }
    }
    i++;
cond4:
    if (i < n) goto body4;
end:
    return a;
}
