#include "types.h"

typedef struct {
    u8 pad0[0x10];
    u8 b10;
    u8 b11;
    u8 b12;
    s8 b13;
    u8 pad14[8];
    u32 f1c_0 : 1;
    u32 f1c_1 : 1;
    u32 f1c_2 : 1;
    u32 f1c_3 : 1;
} E;

typedef struct {
    u32 f0;
    E *e;
    u8 pad8[0xc];
    u16 h14;
    u16 h16;
    s32 f18;
} O;

extern void Heap_FreeById(s32 a, s32 *b);
extern s32 Heap_AllocById(s32 a, s32 b);

void UiText_RebuildBuffer(O *o)
{
    s32 sz = 0;
    s32 a = 1;
    E *e;

    if (o->f18 != -1) {
        if (o->h16 != 0) {
            a = 8;
        }
        Heap_FreeById(a, &o->f18);
        o->f18 = -1;
    }
    e = o->e;
    if (e != 0) {
        if (e->f1c_1 != 0) {
            sz = e->b11 * (e->b10 * (e->b13 << 6));
        }
        if (e->f1c_3 != 0) {
            o->h16 = 1;
            a = 8;
        }
    }
    if (sz == 0) {
        o->f18 = -1;
        return;
    }
    o->f18 = Heap_AllocById(a, sz);
}
