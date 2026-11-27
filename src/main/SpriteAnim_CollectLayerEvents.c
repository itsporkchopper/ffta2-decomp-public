#include "types.h"

typedef struct {
    u8 pad[0x10];
    s16 *f10;
} T;

typedef struct {
    T *f0;
    u8 pad4[4];
    u8 *f8;
    u8 pad[0x32 - 0xc];
    s16 f32;
    s16 f34;
    u8 pad2[0x44 - 0x36];
} E;

typedef struct {
    u8 pad[0x144];
    u32 f144;
} O;

s32 SpriteAnim_CollectLayerEvents(s16 *out, O *o, s32 idx)
{
    E *e = &((E *)((u8 *)o + 0x30))[idx];
    s32 n;
    u8 *cur;
    u8 *end;
    u8 *first;
    s16 *tab;
    if (e->f8 == 0) return 0;
    if (e->f0 == 0) return 0;
    if (e->f32 < e->f34 - 1) return 0;
    tab = e->f0->f10;
    cur = e->f8 + 0x10;
    end = (u8 *)(tab + 2) + ((s32)tab[0] - 1) * 16;
    if (cur > end) return 0;
    first = 0;
    n = 0;
    for (;;) {
        if (first == cur) break;
        if (*cur != 8) break;
        if (first == 0) first = cur;
        if (out != 0) {
            out[n] = *(s16 *)(cur + 8);
        }
        cur += 16;
        n++;
        if (cur > end) {
            if ((o->f144 & 0x400) == 0) break;
            cur = (u8 *)e->f0->f10 + 4;
        }
        if (*(u16 *)(cur + 2) != 0) break;
    }
    return n;
}
