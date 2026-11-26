#include "types.h"
#pragma opt_common_subs off
#pragma opt_lifetimes off
#pragma opt_loop_invariants off
#pragma opt_strength_reduction off

typedef struct { u8 pad[0x1c]; u8 *f1c; } G2;
extern G2 gItemInfoSpriteLoad;
extern u8 gItemInfoAbilityProgressBarTemplate[];
extern void *Mem_AllocByCategory(u32 a, u32 b);
extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern void MI_CpuCopy8(void *a, void *b, u32 n);
extern void TransferQueue_PushAndFree(u32 a, u8 *b, void *c, u32 d);
extern void TransferQueue_Push(u32 a, u8 *b, void *c, u32 d);

void ItemInfo_UploadAbilityProgressBar(u32 sel, u32 v1, u32 v2)
{
    s32 odd;
    s32 i;
    u8 *buf;
    u32 off;
    s32 n;
    u32 start;
    s32 half;
    u32 q;
    u32 rem;
    u8 *z;
    u32 w;

    switch (sel) {
    case 0: off = 0x2d00; break;
    case 1: off = 0x3100; break;
    case 2: off = 0x3400; break;
    case 3: off = 0x3780; break;
    case 4: off = 0x3880; break;
    case 5: off = 0x3980; break;
    case 6: off = 0x3a80; break;
    case 7: off = 0x3b80; break;
    default: return;
    }
    if (v2 == 0) {
        z = Mem_AllocByCategory(0x100, 0);
        MI_CpuFill8(z, 0, 0x100);
        TransferQueue_PushAndFree(0x23, gItemInfoSpriteLoad.f1c + off, z, 0x100);
        return;
    }
    if (v1 >= v2) {
        TransferQueue_Push(0x23, gItemInfoSpriteLoad.f1c + off, gItemInfoAbilityProgressBarTemplate, 0x100);
        return;
    }
    n = (s32)((v2 - v1) * 0x3e) / (s32)v2 + 1;
    buf = Mem_AllocByCategory(0x100, 0);
    q = (u32)n >> 3;
    start = 7 - q;
    rem = n & 7;
    if (rem == 0) start++;
    MI_CpuCopy8(gItemInfoAbilityProgressBarTemplate, buf, 0x100);
    i = start + 1;
    goto c1;
b1:
    MI_CpuFill8(buf + i * 0x20, 0, 0x20);
    i++;
c1:
    if (i < 8) goto b1;
    if (q + start == 8) {
        MI_CpuFill8(buf + start * 0x20, 0, 0x20);
    } else {
        i = 0;
        half = rem >> 1;
        start = (u32)(buf + start * 0x20);
        goto c2;
b2:
        odd = n & 1;
        {
            w = ((u32 *)start)[i];
            if (odd == 0) {
                switch (half) {
                case 1: w &= 0x00ffffff; break;
                case 2: w &= 0xffff; break;
                case 3: w &= 0xff; break;
                case 4: w = 0; break;
                }
            } else {
                switch (half) {
                case 0: w &= 0x0fffffff; break;
                case 1: w &= 0xfffff; break;
                case 2: w &= 0xfff; break;
                case 3: w &= 0xf; break;
                }
            }
            ((u32 *)start)[i] = w;
            i++;
        }
c2:
        if (i < 8) goto b2;
    }
    TransferQueue_PushAndFree(0x23, gItemInfoSpriteLoad.f1c + off, buf, 0x100);
}
