#include "types.h"
typedef struct N { struct N *next; u32 f[5]; } N;
typedef struct { N *f0; u32 f4; N *f8; N *fc; N *f10; u32 f14; s32 f18; s32 f1c; u32 f20; } G;
extern G data_0211ed80;
extern N *data_0211eda4[];
extern u8 data_0211f060[];
extern u32 func_02008b2c(void);
extern void func_02008b40(u32);
extern u32 func_02009eec(u32);
extern void func_02007b7c(void *, u32);
extern s32 func_0200ac9c(u32, N *, u32);
extern void func_0200a478(void);
u32 func_0200a0bc(u32 flags) {
    u32 s;
    s = func_02008b2c();
    if (data_0211ed80.f8 == 0) {
        func_02008b40(s);
        return 1;
    }
    if (data_0211ed80.f1c >= 8) {
        if ((flags & 1) == 0) {
            func_02008b40(s);
            return 0;
        }
        do {
            func_02009eec(1);
        } while (data_0211ed80.f1c >= 8);
        if (data_0211ed80.f8 == 0) {
            func_02008b40(s);
            return 1;
        }
    }
    func_02007b7c(data_0211f060, 0x1800);
    if (func_0200ac9c(7, data_0211ed80.f8, 0) < 0) {
        if ((flags & 1) == 0) {
            func_02008b40(s);
            return 0;
        }
        goto cond;
    body:
        func_02008b40(s);
        func_02009eec(0);
        s = func_02008b2c();
        func_02007b7c(data_0211f060, 0x1800);
        if (data_0211ed80.f8 == 0) {
            func_02008b40(s);
            return 1;
        }
    cond:
        if (data_0211ed80.f1c >= 8) goto body;
        if (func_0200ac9c(7, data_0211ed80.f8, 0) < 0) goto body;
    }
    data_0211eda4[data_0211ed80.f18] = data_0211ed80.f8;
    data_0211ed80.f18 = data_0211ed80.f18 + 1;
    if (data_0211ed80.f18 > 8) data_0211ed80.f18 = 0;
    data_0211ed80.f8 = 0;
    data_0211ed80.fc = 0;
    data_0211ed80.f1c = data_0211ed80.f1c + 1;
    data_0211ed80.f20 = data_0211ed80.f20 + 1;
    func_02008b40(s);
    if (flags & 2) func_0200a478();
    return 1;
}
