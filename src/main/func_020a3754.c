#include "types.h"
extern void func_02009594(void *, s32, s32);
extern s32 func_020a287c(s32);
extern s32 func_0201d65c(void);
extern void func_02006be8(void *, const char *, ...);
extern s32 func_0201fe38(void *);
extern s32 func_0201fea0(s32);
extern void func_0201ffe8(s32);
extern const char data_0211d0d8[];
extern const char data_0211d0f4[];
s32 func_020a3754(s32 k) {
    u8 buf[0x80];
    s32 a, b;
    func_02009594(buf, 0, 0x80);
    if (func_020a287c(k) != 0) {
        func_02006be8(buf, data_0211d0d8, func_0201d65c(), k);
    } else {
        func_02006be8(buf, data_0211d0f4, k);
    }
    a = func_0201fe38(buf);
    b = func_0201fea0(a);
    func_0201ffe8(a);
    return b;
}
