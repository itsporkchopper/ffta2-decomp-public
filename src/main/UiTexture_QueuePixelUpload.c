#include "types.h"
typedef struct { u8 pad[0x34]; s32 f34; s32 f38; u8 pad2[0x40]; s32 f7c; s32 f80; } O;
extern s32 UiTexture_GetPixelDataSize(O *);
extern void GraphicsTransfer_QueueBuffer(s32, s32, s32, s32);
void UiTexture_QueuePixelUpload(O *o, s32 v) {
    s32 n;
    s32 c;
    s32 b;
    s32 a;
    if (o == 0) {
        return;
    }
    o->f34 = v;
    n = UiTexture_GetPixelDataSize(o);
    b = o->f38;
    if (b == -1) {
        return;
    }
    a = o->f34;
top:
    if (n > 0x2000) {
        c = 0x2000;
        n -= 0x2000;
    } else {
        c = n;
        n = 0;
    }
    GraphicsTransfer_QueueBuffer(a, b, c, 0);
    if (n == 0) {
        o->f7c = a;
        o->f80 = b;
        return;
    }
    a += c;
    b += c;
    goto top;
}
