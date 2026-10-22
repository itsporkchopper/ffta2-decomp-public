#include "types.h"

typedef struct { u8 pad[0xc]; void (*cb)(s32); } C;

typedef struct {
    u32 w0;
    void *w4;
    void *w8;
    void *wc;
    void *w10;
    void *w14;
    u8 pad18[0x30 - 0x18];
    void *w30;
} G;

extern G *data_ov009_02134e6c;
extern u16 data_ov009_02134e62;
extern void *data_ov009_02134e68;
extern void *data_ov009_02134e64;
extern u32 data_0212f280;

extern void func_02042534(void *a, s32 b, s32 c);
extern void func_0208a55c(s32 a, s32 b, s32 c);
extern s32 func_0208a5bc(void);
extern void func_020423a0(void *a);
extern void func_02006ba0(u32 a);
extern void func_0201f698(s32 a);
extern void func_020b26d8(void *a);
extern s32 func_020b204c(void *a);
extern void func_020e0f6c(void);
extern s32 func_0210cea4(void);
extern void func_02112c40(void *a, s32 b);
extern void func_0201dcb8(void *a);
extern void func_02083d20(void);
extern void func_020a3924(u32 a);
extern void func_020a2c4c(void);
extern void func_020a3cb8(void);
extern void func_020b1950(void);
extern void func_0201f188(void *a);
extern void func_020a152c(void);
extern void func_020cab94(void);
extern void func_0201ee78(s32 a);

void func_ov009_021339fc(C *c)
{
    s32 one;
    void *p;

    func_02042534(data_ov009_02134e6c->w30, 0x1e, 0);
    func_0208a55c(1, 0x1e, 0);
    one = 1;
    for (;;) {
        if (func_0208a5bc()) break;
        c->cb(one);
    }
    func_020423a0(data_ov009_02134e6c->w30);
    func_02006ba0(data_ov009_02134e62);
    data_ov009_02134e62 = 0;
    func_0201f698(0);
    func_020b26d8(data_ov009_02134e6c->w4);
    one = 1;
    p = data_ov009_02134e6c->w4;
    for (;;) {
        if (func_020b204c(p)) break;
        c->cb(one);
    }
    func_020e0f6c();
    if (func_0210cea4() == 2) {
        func_02112c40(c, 1);
    }
    one = 1;
    p = 0;
    for (;;) {
        if (func_020b204c(p)) break;
        c->cb(one);
    }
    func_0201dcb8(data_ov009_02134e6c->w8);
    func_0201dcb8(data_ov009_02134e6c->wc);
    func_0201dcb8(data_ov009_02134e6c->w10);
    func_0201dcb8(data_ov009_02134e6c->w14);
    func_02083d20();
    func_020a3924(data_ov009_02134e6c->w0);
    func_020a3924(data_0212f280);
    data_0212f280 = 0;
    func_020a2c4c();
    func_020a3cb8();
    func_020b1950();
    func_0201f188(data_ov009_02134e68);
    func_0201f188(data_ov009_02134e64);
    func_0201f188(data_ov009_02134e6c);
    func_020a152c();
    if (func_0210cea4() == 2) {
        func_020cab94();
    }
    func_0201ee78(1);
}
