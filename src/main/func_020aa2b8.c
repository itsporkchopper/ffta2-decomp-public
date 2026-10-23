#include "types.h"
extern void func_02101ea8(void *, s32);
extern void func_02007b7c(u32, u32);
extern void func_0200542c(u32, u32, u32);
extern void func_0208610c(u32);
extern struct { u8 pad[0x6d6]; u8 f6d6; } data_02130510;
extern struct { u32 pad[4]; u32 f10; u32 f14; u32 f18; } data_02130dec;
extern char data_02130dc8[];

void func_020aa2b8(void)
{
    if (data_02130510.f6d6 == 0) {
        func_02101ea8(data_02130dc8, 0);
    }
    data_02130dec.f18 = 0;
    func_02007b7c(data_02130dec.f14, data_02130dec.f10);
    func_0200542c(data_02130dec.f14, data_02130dec.f18, data_02130dec.f10);
    if (data_02130510.f6d6 != 0) return;
    func_0208610c(data_02130dec.f14);
    data_02130dec.f14 = 0;
}
