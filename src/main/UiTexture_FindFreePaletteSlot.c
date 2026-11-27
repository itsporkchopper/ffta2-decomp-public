#include "types.h"
typedef struct { s32 a; s32 b; } E;
typedef struct { u8 pad[0x3c]; E e[8]; } O;
s32 UiTexture_FindFreePaletteSlot(O *o) {
    s32 i;
    E *e;
    if (o == 0) {
        return -1;
    }
    e = o->e;
    i = 0;
    goto cond;
body:
    if (e->a == -1) {
        return i;
    }
    i++;
    e++;
cond:
    if (i < 8) goto body;
    return -1;
}
