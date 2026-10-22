#include "types.h"

typedef struct {
    u8 pad[0xc];
    void (*cb)(s32);
} Self;

extern u8 *data_ov010_021357a0;
extern u8 data_ov010_02135760[];
extern u8 data_ov010_02135768[];
extern u8 data_ov010_02135774[];
extern u8 data_ov010_02135780[];

extern s32 func_02020014(void);
extern void func_02020070(u32 a);
extern u8 *func_0201f134(s32 a, s32 b, s32 c, s32 d);
extern void func_02009594(void *p, s32 v, s32 n);
extern void func_0208a55c(s32 a, s32 b, s32 c);
extern void func_ov010_02133f08(void *self, s32 *a, s32 *b);
extern s32 func_0201d61c(void);
extern s32 func_0201d62c(void);
extern s32 func_ov010_02133f7c(void);
extern void func_020210b4(s32 a);
extern void func_020a1b3c(s32 a);
extern void func_020a0e74(s32 a);
extern void func_020838e4(s32 a);
extern void func_02026454(void);
extern u32 func_0201db30(s32 a, void *b, s32 c, s32 d);
extern void func_02083fd0(void);
extern void func_020840a0(void);
extern void func_ov000_01ffb4f0(void);
extern void func_020a082c(void);
extern void func_020a0820(void);
extern void func_0208f96c(void);
extern void func_020a4768(void *a);
extern u32 func_020a477c(void *a);
extern u32 func_020a41dc(s32 a, void *b, s32 c, s32 d);
extern s32 func_020a3ef4(void);
extern void func_021013f4(void);
extern void func_02101bc0(void *a, s32 b, s32 c);
extern s32 func_02101c54(void *a);
extern s32 func_02101f58(void *a);
extern s32 func_021022bc(void *a);
extern void func_02101da8(void *a);
extern void func_0210206c(void *a, s32 b);
extern void func_021023e4(void *a, s32 b);
extern s32 func_02101e54(void *a);
extern s32 func_0210219c(void *a);
extern s32 func_02102514(void *a);
extern u32 func_02098ea4(s32 a);
extern s32 func_02042268(u32 a);
extern u32 func_020b1cfc(s32 a, s32 b, void *c, s32 d);
extern void func_020b274c(u32 a, s32 b);
extern void func_ov010_02132fc0(void);
extern void func_ov010_02133088(void);
extern void func_ov010_02133cb8(void);
extern void func_ov010_021336d8(void);
extern void func_ov010_0213395c(void);

#define Q (data_ov010_021357a0)
#define W32(o) (*(s32 *)(Q + (o)))
#define WAIT(c) for (;;) { if (c) break; ((Self *)self)->cb(1); }

void func_ov010_0213400c(u8 *self)
{
    struct { u32 a; u8 *p; u8 c, d, e, f; } sp;
    s32 s4, s0;
    u8 *p;

    WAIT(func_02020014());
    func_02020070(0x40000);
    Q = func_0201f134(6, 0x144, 3, 1);
    func_02009594(Q, 0, 0x144);
    func_0208a55c(1, 0, 0);
    func_ov010_02133f08(self, &s4, &s0);
    W32(0xf8) = s4;
    W32(0xfc) = s0;
    W32(0x100) = s0;
    if (func_0201d61c() != 0) {
        W32(0x100) = 0;
        W32(0xf8) = 0;
    }
    if (func_0201d62c() != 0) {
        W32(0x100) = 0;
    }
    W32(0xec) = 0;
    if (W32(0xfc) == 1) {
        W32(0xec) = 1;
    }
    if (W32(0xf8) == 1) {
        W32(0xec) = 2;
    }
    W32(0xf0) = 0;
    W32(0xf4) = func_ov010_02133f7c();
    func_020210b4(5);
    func_020a1b3c(5);
    func_020a0e74(9);
    func_020838e4(9);
    func_02026454();
    W32(0) = func_0201db30(6, func_02083fd0, 0, 0xa9);
    W32(4) = func_0201db30(6, func_020840a0, 0, 0xad);
    W32(8) = func_0201db30(6, func_ov000_01ffb4f0, 0, 0xb0);
    W32(0xc) = func_0201db30(6, func_020a082c, 0, 0xab);
    W32(0x10) = func_0201db30(6, func_020a0820, 0, 0xa8);
    W32(0x14) = func_0201db30(6, func_0208f96c, 0, 0xac);
    func_020a4768(&sp);
    sp.p = data_ov010_02135760;
    sp.c = 1;
    sp.d = 1;
    sp.e = 2;
    sp.f = 3;
    W32(0x18) = func_020a477c(&sp);
    func_020a41dc(0, data_ov010_02135768, 2, 0);
    func_020a41dc(0, data_ov010_02135774, 2, 0);
    func_020a41dc(0, data_ov010_02135780, 2, 0);
    WAIT(func_020a3ef4());
    func_021013f4();
    p = Q;
    func_02009594(p + 0x30, 0, 0x24);
    *(s32 *)(p + 0x48) = -1;
    *(s32 *)(p + 0x4c) = 5;
    p = Q;
    func_02009594(p + 0x9c, 0, 0x28);
    *(s32 *)(p + 0xb8) = -1;
    *(s32 *)(p + 0xbc) = 5;
    p = Q;
    func_02009594(p + 0xc4, 0, 0x28);
    *(s32 *)(p + 0xe0) = -1;
    *(s32 *)(p + 0xe4) = 5;
    p = Q;
    func_02009594(p + 0x54, 0, 0x24);
    *(s32 *)(p + 0x70) = -1;
    p = Q;
    func_02009594(p + 0x78, 0, 0x24);
    *(s32 *)(p + 0x94) = -1;
    func_02101bc0(Q + 0x30, 0x4a, 2);
    func_02101bc0(Q + 0x54, 0x4b, 2);
    func_02101bc0(Q + 0x78, 0x4c, 2);
    func_02101bc0(Q + 0x9c, 0x4d, 2);
    func_02101bc0(Q + 0xc4, 0x4e, 2);
    WAIT(func_02101c54(Q + 0x30) && func_02101f58(Q + 0x54) && func_02101f58(Q + 0x78) && func_021022bc(Q + 0x9c) && func_021022bc(Q + 0xc4));
    func_02101da8(Q + 0x30);
    func_0210206c(Q + 0x54, 0);
    func_0210206c(Q + 0x78, 2);
    func_021023e4(Q + 0x9c, 0);
    func_021023e4(Q + 0xc4, 2);
    WAIT(func_02101e54(Q + 0x30) && func_0210219c(Q + 0x54) && func_0210219c(Q + 0x78) && func_02102514(Q + 0x9c) && func_02102514(Q + 0xc4));
    W32(0x10c) = func_02098ea4(1);
    WAIT(func_02042268(W32(0x10c)));
    W32(0x1c) = func_020b1cfc(0, 0x7c, func_ov010_02132fc0, 0);
    W32(0x20) = func_020b1cfc(0, 0x1c0, func_ov010_02133088, 0);
    W32(0x24) = func_020b1cfc(0, 0x7c, func_ov010_02133cb8, 0);
    W32(0x28) = func_020b1cfc(0, 0x1c0, func_ov010_021336d8, 0);
    W32(0x2c) = func_020b1cfc(0, 0x1c0, func_ov010_0213395c, 0);
    func_020b274c(W32(0x1c), 0);
    func_020b274c(W32(0x20), 0);
    func_020b274c(W32(0x24), 0);
    func_020b274c(W32(0x28), 0);
    func_020b274c(W32(0x2c), 0);
    WAIT(func_02020014());
    func_02020070(0x800);
}
