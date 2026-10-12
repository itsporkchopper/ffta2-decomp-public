#include "types.h"

typedef struct H { u32 w0; u32 w4; u32 w8; } H;
typedef struct G { u8 pad0[0x1c4]; H *p1c4; u8 pad1[0x8470 - 0x1c8]; void *p8470; } G;
typedef struct N {
    u16 h0; u16 h2; u32 w4; u32 w8; u32 wc; u32 w10; u8 pad[0x44 - 0x14];
    u32 w44; u32 w48; u32 w4c;
} N;
extern G *data_ov003_0213f0a0;
extern s32 func_020d0bf8(u32 a);
extern void func_020d0c20(u32 a, u32 b);
extern void func_ov003_02136d40(u32 *a, u32 b);
extern void *func_02098ea4(u32 a);
extern s32 func_02042268(void *a);
extern void func_02042460(void *a, u32 b);
extern N *func_ov003_02137158(void);
extern u32 func_020d0f00(u32 a, void *b, void *c);
extern void func_020d0f0c(u32 a, u32 b);
extern s32 func_02027de8(u32 a);
extern void func_ov003_021371ec(N *a);

u32 func_ov003_02139d40(u32 *a)
{
    N *n;
    if (func_020d0bf8(0x2c) != 0) {
    func_ov003_02136d40(a, 0x1e);
    data_ov003_0213f0a0->p8470 = func_02098ea4(0x30);
    for (;;) {
        if (func_02042268(data_ov003_0213f0a0->p8470) != 0) break;
        ((void (*)(u32))a[3])(1);
    }
    func_02042460(data_ov003_0213f0a0->p8470, 0);
    func_020d0c20(0x2c, 0);
    n = func_ov003_02137158();
    n->w44 = 0x1000;
    n->h2 = 1;
    n->w4c = 0x1f;
    n->w4 = data_ov003_0213f0a0->p1c4->w4;
    n->w8 = data_ov003_0213f0a0->p1c4->w8;
    n->w48 = 0x15fd8;
    n->w10 = func_020d0f00(0xf, &n->pad[0], &n->w4c);
    func_020d0f0c(n->w10, 1);
    goto cond;
body:
    ((void (*)(u32))a[3])(1);
cond:
    if (func_02027de8(n->w10) != 5) goto body;
    func_ov003_021371ec(n);
    return 1;
    } else {
        return 0;
    }
}
