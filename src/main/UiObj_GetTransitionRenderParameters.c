#include "types.h"

typedef struct { s16 x, y; u8 z; } Out;
typedef struct { u8 kind; u8 fl; u16 pad; s16 a; s16 b; } E;
typedef struct {
    u8 pad0[0x48];
    E e[1];
    u8 pad50[0x10 - 8];
    s16 f60;
    u8 pad62;
    u8 f63;
} Q;

void UiObj_GetTransitionRenderParameters(u8 *o, Out *out)
{
    E *e;
    s32 sc;
    u8 k;
    out->y = 0;
    out->x = 0;
    out->z = o[0x6a];
    k = o[0x63];
    if (k == 0xff) {
        return;
    }
    e = (E *)(o + 0x48) + k;
    sc = *(s16 *)(o + 0x60);
    if (e->kind == 1) {
        s32 a = e->a;
        s32 b = e->b;
        out->x = a - (a * sc) / 4096;
        out->y = b - (b * sc) / 4096;
    }
    if (((u32)(e->fl << 31) >> 31) == 0) {
        return;
    }
    out->z = (out->z * sc) / 4096;
}
