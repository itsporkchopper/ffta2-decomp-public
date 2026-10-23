#include "types.h"

typedef struct {
    u32 cb0;
    u32 pad4;
    u32 f8;
    u32 fc;
    u8 pad10[0x14];
    u16 f24;
    u16 f26;
    u32 f28;
    u32 f2c;
    u8 pad30[0x68];
    u32 f98;
    u8 pad9c[8];
    u32 fa4;
    u8 padA8[0xb0];
    u32 f158;
    u32 f15c;
    u32 f160;
    u32 f164;
    u32 f168;
    u8 pad16c[0x18];
    u32 f184;
    u32 f188;
    u32 f18c;
    u32 f190;
    u32 f194;
} G;

extern G data_0211e9a4;
extern u8 data_0211e9cc[];
extern u8 data_0211ea98[];
extern u8 data_0211e9c8[];
extern u8 data_0211e9d8[];
extern u8 data_0211ec20[];
extern u8 data_027e0000[];
extern char abs_00001000[];
extern char abs_00000400[];

extern void func_02007584(u32);
extern void func_020075ac(void);
extern void func_02007034(void *, void *, u32, void *, u32, u32);

#pragma opt_propagation off
void func_02006eec(void)
{
    s32 sz;
    u32 zero;
    u32 top;

    if (data_0211e9a4.fc != 0) {
        return;
    }
    zero = 0;
    data_0211e9a4.fc = 1;
    data_0211e9a4.f8 = (u32)data_0211e9cc;
    data_0211e9a4.f164 = 0x10;
    data_0211e9a4.f160 = zero;
    data_0211e9a4.f158 = 1;
    data_0211e9a4.f15c = zero;
    data_0211e9a4.f168 = zero;
    data_0211e9a4.f2c = (u32)data_0211ea98;
    data_0211e9a4.f28 = (u32)data_0211ea98;
    sz = (s32)abs_00001000;
    if (sz > 0) {
        top = (u32)data_027e0000 + 0x3f80 - (u32)abs_00000400;
    } else {
        top = 0x27e1380;
    }
    data_0211e9a4.f184 = top - sz;
    data_0211e9a4.f188 = (u32)data_027e0000 + 0x3f80 - (u32)abs_00000400;
    data_0211e9a4.f18c = 0;
    *(u32 *)(data_0211e9a4.f188 - 4) = 0xfddb597d;
    *(u32 *)data_0211e9a4.f184 = 0x7bf9dd5b;
    data_0211e9a4.f194 = 0;
    data_0211e9a4.f190 = 0;
    data_0211e9a4.f24 = 0;
    data_0211e9a4.f26 = 0;
    *(u32 *)0x27fffa0 = (u32)data_0211e9c8;
    func_02007584(0);
    func_02007034(data_0211e9d8, func_020075ac, 0, data_0211ec20, 0xc8, 0x1f);
    data_0211e9a4.fa4 = 0x20;
    data_0211e9a4.f98 = 1;
}
