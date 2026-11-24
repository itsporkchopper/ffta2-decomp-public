#include "types.h"

typedef struct {
    u8 pad0[0x12];
    u16 h12;
} A;

typedef struct {
    u8 pad[0x14];
    A *a;
    u8 pad18[4];
    u8 b1c;
    u8 b1d;
} O;

extern void *UiTexture_GetPaletteAddress(A *a, u32 b);

void *UiImage_GetPaletteAddress(O *o)
{
    A *a = o->a;
    void *r = UiTexture_GetPaletteAddress(a, o->b1d);
    if (o->b1d == 0) {
        r = (void *)((u32)r + o->b1c * a->h12);
    }
    return r;
}
