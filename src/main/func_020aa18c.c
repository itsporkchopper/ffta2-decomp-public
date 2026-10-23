#include "types.h"
extern void func_02102954(void *, s32);
extern void func_020a18a4(s32, void *);
extern u32 func_020a1768(s32, u32);
extern void func_02007b7c(u32, u32);
extern void func_02005588(u32, u32, u32);
extern void func_0208610c(u32);
extern char data_02130d78[];
extern char data_02130d94[];
extern struct { u8 pad[0x6d6]; u8 f6d6; } data_02130510;
extern struct { u32 pad[5]; u32 f14; u32 f18; u32 f1c; } data_02130da0;

void func_020aa18c(void)
{
    if (data_02130510.f6d6 == 0) {
        func_02102954(data_02130d78, 0);
    } else {
        func_020a18a4(10, data_02130d94);
    }
    data_02130da0.f1c = func_020a1768(10, data_02130da0.f14);
    func_02007b7c(data_02130da0.f18, data_02130da0.f14);
    func_02005588(data_02130da0.f18, data_02130da0.f1c, data_02130da0.f14);
    if (data_02130510.f6d6 != 0) return;
    func_0208610c(data_02130da0.f18);
    data_02130da0.f18 = 0;
}
