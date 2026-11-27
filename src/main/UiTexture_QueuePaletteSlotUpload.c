#include "types.h"
typedef struct { s32 a; s32 b; } E;
typedef struct { u8 pad[0xc]; u16 fc; u8 pad2[0x2e]; E e[8]; } O;
extern void GraphicsTransfer_QueuePaletteBuffer(s32, s32, s32, s32);
void UiTexture_QueuePaletteSlotUpload(O *o, s32 v, s32 u, s32 i) {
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
    e = o->e;
    e[i].b = v;
    if (e[i].a == -1) {
        return;
    }
    GraphicsTransfer_QueuePaletteBuffer(e[i].b, e[i].a, u, 0);
}
