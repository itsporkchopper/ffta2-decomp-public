#include "types.h"

typedef struct { u8 b; u8 p[15]; } E;

typedef struct {
    u8 pad0[0x85];
    u8 f85;
    u8 pad1[0x376 - 0x86];
    u16 f376;
    E e[1];
} O;

typedef struct { u8 a; u8 pad; u16 b; u16 c; } R;

extern u16 ItemSelect_GetSelectedItem(void *p);

s32 ItemSelect_ConsumeResult(O *o, R *r)
{
    u8 v = o->f85;
    if (v == 0) return 0;
    switch (v) { case 0: return 0; default: break; }
    if (r != 0) {
        r->a = v;
        r->b = o->e[o->f376].b;
        r->c = ItemSelect_GetSelectedItem(*(void **)((u8 *)o + 0x3fc));
    }
    o->f85 = 0;
    return 1;
}
