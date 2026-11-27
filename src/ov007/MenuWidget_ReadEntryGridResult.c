#include "types.h"

typedef struct E { u16 id; u8 m; u8 lo : 4; } E;
typedef struct S {
    u8 pad[0x84];
    u8 b84;
    u8 pad1[3];
    E e[400];
    u8 pad2[0x704 - 0x88 - 1600];
    s16 idx;
    u8 pad3[0x72c - 0x706];
    s32 f0 : 1;
    s32 f1 : 1;
    s32 f2 : 1;
    s32 f3 : 1;
} S;
typedef struct R { u8 a; u8 b; u16 c; } R;

u32 MenuWidget_ReadEntryGridResult(S *s, R *out)
{
    u8 b;
    if (out != 0) out->a = 0;
    if (s->f2) {
        if (out != 0) out->a = 4;
        return 1;
    }
    if (s->f1) {
        if (out != 0) out->a = 3;
        return 0;
    }
    if (s->f3) {
        if (out != 0) out->a = 5;
        return 0;
    }
    b = s->b84;
    if (b == 0) return 0;
    switch (b) {
    case 0:
        return 0;
    default:
        break;
    }
    if (out != 0) {
        E *e;
        out->a = b;
        e = &s->e[s->idx];
        out->c = e->id;
        out->b = e->lo;
    }
    return 1;
}
