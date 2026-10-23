#include "types.h"
typedef struct { s32 a, b, c, d; } V;
typedef struct { u8 pad0[8]; void *f8; u8 pad1[0x34]; V f40; V f50; u8 pad2[0x26c - 0x60]; s32 f26c; } O;
extern void func_ov000_01ffe94c(V *v, V *w);
extern void func_ov000_01ffd224(void);
extern void func_ov000_01ffd29c(V *a, V *b);
void func_02031d54(O *o)
{
    V s = {0, 0, 0, 0};
    func_ov000_01ffe94c(&s, (V *)((u8 *)o + 0x40));
    if (o->f8 != 0) {
        func_ov000_01ffd224();
        func_ov000_01ffd29c(&s, &s);
    }
    o->f50 = s;
    o->f26c = 0x1000;
}
