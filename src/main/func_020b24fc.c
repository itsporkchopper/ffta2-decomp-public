#include "types.h"

typedef struct {
    u8 on;
    u8 flag : 1;
    u8 padf : 7;
    u16 f2;
    s16 f4;
    s16 f6;
} Slot;

typedef struct O {
    u32 f0;
    struct O *parent;
    struct O *child[4];
    u8 count;
    u8 idx;
    u8 pad1a[0x48 - 0x1a];
    Slot slots[2];
    s32 f58;
    s32 f5c;
    s16 f60;
    u8 f62;
    u8 f63;
    u32 f64;
    s16 f68;
    u8 pad6a[0x78 - 0x6a];
    u32 b0 : 1;
    u32 b1 : 1;
    u32 b2 : 1;
    u32 b3 : 1;
    u32 b4 : 1;
    u32 b5 : 1;
    u32 b6 : 1;
    u32 b7 : 1;
    u32 b8 : 1;
    u32 pad9 : 1;
    u32 busy : 1;
    u32 id : 8;
    u32 rest : 13;
} O;

typedef struct { u32 a, b, c; } V3;

typedef struct {
    u16 a;
    s16 b;
    s16 c;
    u8 f6;
} Src;

void func_020b24fc(O *o, u32 i, Src *s)
{
    Slot *t;

    if (o == 0) {
        return;
    }
    if (i >= 2) {
        return;
    }
    t = &o->slots[i];
    if (s == 0) {
        t->on = 0;
        return;
    }
    if (s->a == 0) {
        t->on = 0;
        return;
    }
    t->on = 1;
    t->flag = s->f6;
    t->f2 = s->a;
    t->f4 = s->b;
    t->f6 = s->c;
}
