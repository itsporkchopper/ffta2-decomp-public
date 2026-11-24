#include "types.h"

typedef struct { u8 pad[0x10]; u8 *f10; } O;
typedef struct {
    O *f0; u32 f4; u8 *f8; u8 pad[0x1c]; u16 f28; u8 p2[6]; s8 f30; s8 f31; u16 f32; u16 f34;
    u8 p3[0x44 - 0x36];
} E;
typedef struct {
    u8 p0[0x10]; s32 tab[2][4]; E e[4]; u8 p2[0x142 - 0x30 - 4 * 0x44];
    u8 f142; u8 f143; u8 p3[0]; u32 f144;
} S;

#pragma opt_loop_invariants off
#pragma opt_strength_reduction off
s32 SpriteAnim_TrySetFrame(S *a, s32 b, u8 c)
{
    u32 i; s32 any; s32 empty; u32 ci = c & 1;
    i = any = 0;
    empty = 1;
    goto cond;
body:
    if (a->tab[ci][i] != -1) {
        E *e;
        empty = 0;
        e = &a->e[i];
        if (c == a->f142 && e->f30 == b) {
            goto next;
        }
        a->f142 = c;
        a->f143 = c;
        e->f30 = (u8)b;
        e->f31 = b;

        e->f28 = 0xffff;
        e->f8 = e->f0->f10 + 4 + e->f30 * 16;
        any = 1;
        e->f34 = 0;
        e->f32 = 0;
    }
next:
    i++;
cond:
    if (i < 4) goto body;
    if (any != 0) {
        a->f144 &= 0xffff9e7f;
    }
    return empty == 0;
}
