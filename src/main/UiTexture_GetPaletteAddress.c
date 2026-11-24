#include "types.h"
typedef struct { s32 a; s32 b; } E;
typedef struct { u8 pad[0x3c]; E e[8]; } O;
s32 UiTexture_GetPaletteAddress(O *o, s32 i) {
    return o->e[i].a;
}
