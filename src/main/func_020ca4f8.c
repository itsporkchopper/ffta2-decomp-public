#include "types.h"

typedef struct { u16 h0, h2, h4, h6, h8, ha, hc, he; u8 b10, b11, b12, b13; u16 h14; s16 h16; } D;
extern D data_02131420;
extern void func_02009594(void *, s32, s32);
extern void func_0200d9c8(void);
extern s32 func_0200da40(void *);
extern void func_02008e98(void);
extern void func_0200dad4(void *);

void func_020ca4f8(void)
{
    u32 buf[2];
    func_02009594(&data_02131420, 0, 0x18);
    data_02131420.b10 = 1;
    data_02131420.h4 = 0;
    data_02131420.h6 = 0;
    func_0200d9c8();
    if (func_0200da40(buf) == 0) {
        func_02008e98();
    }
    func_0200dad4(buf);
}
