#include "types.h"
extern s32 MenuWidget_GetEntryGridOrder(u32 id);
#pragma opt_common_subs off
#pragma opt_propagation off
#pragma opt_strength_reduction off
u32 MenuWidget_FindAdjacentGridEntryByOrder(u8 *s, s32 flag)
{
    s32 lim;
    s32 v;
    u8 * b;
    s32 cur;
    s32 best;
    s32 i;
    best = 400;

    if (s == 0) return 0xffff;
    cur = MenuWidget_GetEntryGridOrder(*(u16 *)(s + 0x86));
    if (cur == 0xffff) {
        if (flag != 0) cur = 0x200;
        else cur = 0xffff - 0x10000;
    }
    if (flag != 0) lim = 0;
    else lim = 0x200;
    i = 0;
    goto cond;
body:
    b = s + 0x88;
    v = MenuWidget_GetEntryGridOrder(*(u16 *)(b + i * 4));
    if (v == 0xffff) goto next;
    if (flag != 0) {
        if (v >= cur) goto next;
        if ((u32)v <= (u32)lim) goto next;
    } else {
        if (v <= cur) goto next;
        if ((u32)v >= (u32)lim) goto next;
    }
    lim = v;
    best = i;
next:
    i++;
cond:
    if (i < 400) goto body;
    if (best != 400) { b = s + 0x88; return *(u16 *)(b + best * 4); }
    b = s + 0x88;
    if (flag != 0) i = *(u16 *)(s + 0x6ca);
    else i = *(u16 *)(s + 0x6c8);
    return *(u16 *)(b + i * 4);
}
