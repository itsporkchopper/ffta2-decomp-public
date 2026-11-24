#include "types.h"

typedef struct {
    u8 pad0[0xc];
    u16 h0c;
    u8 pad0e[0x2a];
    u8 *p38;
} A;

typedef struct {
    u8 pad0[0x12];
    u8 b12;
} E;

typedef struct {
    u32 f0;
    E *e;
    u8 pad[0xc];
    A *a;
} O;

u8 *UiImage_GetTextureAddress(O *o)
{
    u8 *p;
    u32 h;
    if (o->a == 0) {
        return 0;
    }
    h = o->a->h0c;
    p = o->a->p38;
    if (h & 0x40) {
        p += o->e->b12 << 7;
    } else if (h & 0x200) {
        p += o->e->b12 << 9;
    }
    return p;
}
