#include "types.h"
#pragma opt_strength_reduction off
typedef struct { u8 pad[0x1a]; u8 n : 4; } H;
s16 func_020760e8(u8 *o, s16 *b)
{
    s16 sum = 0;
    s32 i = 0;
    s32 j;
    s32 off;
    u8 *e;
    *b = 0;
    goto cond;
body:
    off = i * 0x38;
    if ((*(u16 *)(o + 0x64 + off) & 1) == 0) goto next;
    if ((*(u16 *)(o + 0x64 + off) & 8) == 0) goto next;
    if ((*(u16 *)(o + 0x64 + off) & 6) == 0) goto next;
    j = 0;
    e = o + off;
    goto cond2;
body2:
    if (o[0x6c + off + j * 4] == 1) {
        if (o[0x6d + off + j * 4] == 1) sum = sum + *(s16 *)(e + j * 4 + 0x6e);
        if (o[0x6d + off + j * 4] == 2) sum = sum - *(s16 *)(e + j * 4 + 0x6e);
    }
    if (o[0x6c + off + j * 4] == 2) {
        if (o[0x6d + off + j * 4] == 1) *b = *b + *(s16 *)(e + j * 4 + 0x6e);
        if (o[0x6d + off + j * 4] == 2) *b = *b - *(s16 *)(e + j * 4 + 0x6e);
    }
    j++;
cond2:
    if (j < (u8)*(u16 *)(e + 0x68)) goto body2;
next:
    i++;
cond:
    if (i < ((H *)o)->n) goto body;
    return sum;
}
#pragma opt_strength_reduction reset
