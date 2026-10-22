#include "types.h"

typedef struct {
    u8 pad0[4];
    void (*cb)(u32, u32, u32);
    u8 pad8[0x30];
    u16 f38;
    u16 f3a;
} T;

extern T data_021209d0;
extern u32 func_02008b2c(void);
extern void func_02008b40(u32);
extern s32 func_0200ac9c(u32, u32, u32);

static inline BOOL ok(void)
{
    return func_0200ac9c(6, 0x3000000, 0) >= 0;
}

void func_0200dbfc(void)
{
    u32 s = func_02008b2c();
    if (!ok()) {
        func_02008b40(s);
        data_021209d0.f38 |= 1;
        if (data_021209d0.cb == 0) {
            return;
        }
        data_021209d0.cb(0, 4, 0);
        return;
    }
    data_021209d0.f3a |= 1;
    data_021209d0.f38 &= ~1;
    func_02008b40(s);
}
