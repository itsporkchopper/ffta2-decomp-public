#include "types.h"
typedef struct { s32 a; s32 b; } E;
typedef struct { u8 pad[0xc]; u16 fc; u16 fe; u8 pad2[0x2c]; E e[8]; } O;
extern s32 UiTexture_FindFreePaletteSlot(O *);
extern void UiTexture_AllocateAndQueuePaletteUpload(E *, u32, s32);
s32 UiTexture_AddPaletteFromMemory(O *o, s32 v, s32 n) {
    s32 i;
    E *t;
    E *e;
    if (o == 0) {
        return -1;
    }
    i = UiTexture_FindFreePaletteSlot(o);
    if (i < 0) {
        return i;
    }
    if ((o->fc & 0x28) != 0 && i == 0) {
        return -1;
    }
    t = o->e;
    e = &t[i];
    e->b = v;
    UiTexture_AllocateAndQueuePaletteUpload(e, o->fe, n);
    return i;
}
