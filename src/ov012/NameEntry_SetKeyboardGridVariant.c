#include "types.h"

typedef struct { u8 pad[0x85]; u8 f85; u8 f86; u8 pad2[0x11]; s32 b0 : 1; s32 b1 : 1; } O;

extern u8 gNameEntryFirstKeyboardLayoutVariantLimit[];

void NameEntry_SetKeyboardGridVariant(O *o, u32 v) {
    u32 lim;
    u32 t = o->f85;
    if (t >= 3) lim = 0;
    else lim = gNameEntryFirstKeyboardLayoutVariantLimit[t * 16];
    if (v >= (u8)lim) return;
    if (v == o->f86) return;
    o->f86 = v;
    o->b1 = 1;
}
