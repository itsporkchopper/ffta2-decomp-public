#include "types.h"

extern BOOL UnitActor_ArePaletteUpdatesEnabled(void *o);
extern void SpriteAnim_SetPaletteUpdatesEnabled(void *a, u32 b);

typedef struct {
    u8 pad[0x10];
    void *f10;
} Q;

typedef struct {
    u8 pad[0x74];
    Q *f74;
    u8 pad2[0xda - 0x78];
    u16 da;
} O;

BOOL UnitActor_SetPaletteUpdatesEnabled(O *o, u32 v)
{
    BOOL old = UnitActor_ArePaletteUpdatesEnabled(o);
    if (v != 0) {
        o->da &= ~8;
    } else {
        o->da |= 8;
    }
    if (o->f74 != 0) {
        SpriteAnim_SetPaletteUpdatesEnabled(o->f74->f10, v);
    }
    return old;
}
