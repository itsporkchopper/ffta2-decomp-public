#include "types.h"
#pragma opt_strength_reduction off
typedef struct { s32 a; s32 b; } E;
typedef struct { u8 pad[0xc]; u16 fc; u8 pad2[0xa]; s32 f18; u8 pad3[0x18]; s32 f34; u8 pad4[4]; E e[8]; s32 f7c; s32 f80; } O;
extern s32 GraphicsTransferQueue_ContainsTransfer(s32, s32);
s32 func_020a34f8(O *o) {
    E *t;
    E *q;
    s32 i;
    s32 a, b;
    if (o == 0) {
        return 1;
    }
    a = o->f7c;
    b = o->f80;
    if (a != 0 && b != -1) {
        if (GraphicsTransferQueue_ContainsTransfer(a, b) != 0) {
            return 0;
        }
    }
    i = 0;
    o->f34 = i;
    o->f7c = i;
    t = o->e;
    goto cond;
body:
    q = &t[i];
    a = q->b;
    b = t[i].a;
    if (a != 0 && b != -1) {
        if (GraphicsTransferQueue_ContainsTransfer(a, b) != 0) {
            return 0;
        }
    }
    q->b = 0;
    i++;
cond:
    if (i < 8) goto body;
    o->fc |= 4;
    o->f18 = 0;
    return 1;
}
