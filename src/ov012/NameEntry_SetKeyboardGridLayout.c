#include "types.h"

typedef struct { u8 pad[0x85]; u8 f85; u8 pad2[0x12]; s32 b0 : 1; s32 b1 : 1; } O;

void NameEntry_SetKeyboardGridLayout(O *o, u32 v) {
    if (v >= 3) return;
    if (v == o->f85) return;
    o->f85 = v;
    o->b1 = 1;
}
