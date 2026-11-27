#include "types.h"
typedef struct { s32 a; s32 b; } E;
typedef struct { u8 pad[0xc]; u16 fc; u16 fe; u8 pad2[0x2c]; E e[8]; } O;
extern void UiTexture_ReleasePaletteAddress(E *, u32);
extern void UiTexture_AllocateAndQueuePaletteUpload(E *, u32, s32);
void UiTexture_ReplacePaletteFromMemory(O *o, s32 i, s32 v, s32 n) {
    E *e;
    if (o == 0) {
        return;
    }
    if (i < 0) {
        i = 0;
    } else if (i > 7) {
        i = 7;
    }
    if ((o->fc & 0x28) != 0 && i == 0) {
        return;
    }
    e = &o->e[i];
    e->b = v;
    UiTexture_ReleasePaletteAddress(e, o->fe);
    UiTexture_AllocateAndQueuePaletteUpload(e, o->fe, n);
}
