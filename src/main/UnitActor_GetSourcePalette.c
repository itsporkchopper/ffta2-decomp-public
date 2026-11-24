#include "types.h"

extern void func_020580dc(void *o);
extern u32 SpriteAnim_GetPaletteData(void *a, void *b, u32 *c);

typedef struct {
    u8 pad[0x10];
    void *f10;
} Q;

typedef struct {
    u8 pad[0x74];
    Q *f74;
    u8 pad2[0xe8 - 0x78];
    u32 e8;
    u16 ec;
} O;

u32 UnitActor_GetSourcePalette(u8 *a, O *o, u32 *out)
{
    u32 r;
    func_020580dc(o);
    if (o->f74 == 0) {
        r = 0;
    } else {
        r = SpriteAnim_GetPaletteData(*(void **)(a + 0x25a4), o->f74->f10, out);
    }
    if (r == 0) {
        *out = o->e8;
        r = o->ec;
    }
    return r;
}
