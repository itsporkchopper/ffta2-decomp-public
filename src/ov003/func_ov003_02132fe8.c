#include "types.h"

typedef struct {
    u8 pad[0xc];
    s32 (*fn)(u32 a);
} Obj;

typedef struct {
    u32 f0;
    u32 f4;
    u32 f8;
    u32 fc;
    u32 f10;
    s16 f14;
    s16 f16;
    u8 f18;
    u8 f19;
    u8 f1a;
    u8 f1b;
    u32 f1c;
    u32 f20;
    u8 pad24[0x14];
    u8 f38;
    u8 pad39[0xf];
    u32 bit0 : 1;
} Cfg;

typedef struct {
    u8 b0;
    u8 pad1[3];
    u32 w4[0x100];
    u16 h404;
    u16 h406;
    u16 h408;
    u16 h40a;
    u16 h40c;
    u8 pad[0x510 - 0x40e];
} Buf;

extern u8 *data_ov003_0213f0a0;
extern s8 data_0213143d;
extern s8 data_0213143f;
extern void func_02009594(void *a, u32 b, u32 c);
extern void func_020850f8(u32 a, void *b, void *c);
extern u32 func_02055ab0(Cfg *a, Buf *b);
extern s32 func_0201d61c(void);
extern s32 func_0201d62c(void);
extern u32 func_02053ae0(u32 a, u32 b);
extern void func_0205668c(u32 a, u32 b);
extern void func_0205370c(u32 a);
extern s32 func_0205355c(u32 a);
extern s32 func_020d0c50(u32 a);
extern void func_ov003_021377d0(void);
extern void func_ov003_021376d8(void);
extern void func_020cab04(Obj *a, u32 b);
extern void func_020538e0(u32 a);
extern void func_02053924(u32 a);
extern u32 func_02053a58(u32 a);
extern void func_0201e80c(Obj *a, u32 *b, u32 c);
extern void func_0210cec4(u32 a);
extern void func_020caa84(Obj *a, u32 b);

s32 func_ov003_02132fe8(Obj *obj)
{
    u32 h;
    Cfg cfg;
    Buf *buf;
    u32 k;
    u32 r;
    u32 sel;
    s32 done;

    buf = (Buf *)(data_ov003_0213f0a0 + 0xb4 + 0x8800);
    func_02009594(&cfg, 0, 0x4c);
    cfg.f0 = 0;
    cfg.f4 = 1;
    cfg.f8 = 3;
    cfg.f10 = 1;
    cfg.fc = 1;
    cfg.f14 = -4;
    cfg.f16 = 4;
    cfg.f1a = 0;
    cfg.f20 = 0;
    cfg.f1c = 0;
    cfg.f38 = 0x48;
    if (data_0213143d == 2) {
        cfg.bit0 = 1;
    }
    func_02009594(buf, 0, 0x510);
    buf->h408 = 0x2345;
    func_020850f8(buf->h408, &buf->w4[0], &buf->w4[0x100]);
    buf->h40a = 0x2346;
    func_020850f8(buf->h40a, &buf->w4[1], &buf->w4[0x100]);
    buf->h40c = 0x2348;
    func_020850f8(buf->h40c, &buf->w4[2], &buf->w4[0x100]);
    cfg.f1a = 3;
    cfg.f1b = data_0213143f;
    buf->b0 = 3;
    h = func_02055ab0(&cfg, buf);
    if (func_0201d61c() != 0) {
        func_0205668c(h, func_02053ae0(h, 0x2345));
    }
    if (func_0201d62c() != 0) {
        func_0205668c(h, func_02053ae0(h, 0x2345));
    }
    func_0205370c(h);
    k = 1;
    for (;;) {
        if (func_0205355c(h) == 2) {
            break;
        }
        obj->fn(k);
    }
    return 0;
}
