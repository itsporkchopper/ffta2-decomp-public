#include "types.h"
extern u16 data_0211e8e4[];
extern void func_02003690(u32);
void func_020039d8(s32 m) {
    data_0211e8e4[0] = ~m & (data_0211e8e4[0] | data_0211e8e4[2]);
    data_0211e8e4[2] = m;
    switch (m) {
    case 0:
        break;
    case 3:
        *(vu8 *)0x04000241 = 0x8a;
    case 1:
        *(vu8 *)0x04000240 = 0x82;
        break;
    case 2:
        *(vu8 *)0x04000241 = 0x82;
        break;
    case 0x70:
        *(vu8 *)0x04000246 = 0x9a;
    case 0x30:
        *(vu8 *)0x04000245 = 0x92;
    case 0x10:
        *(vu8 *)0x04000244 = 0x82;
        break;
    case 0x50:
        *(vu8 *)0x04000246 = 0x92;
        *(vu8 *)0x04000244 = 0x82;
        break;
    case 0x60:
        *(vu8 *)0x04000246 = 0x8a;
    case 0x20:
        *(vu8 *)0x04000245 = 0x82;
        break;
    case 0x40:
        *(vu8 *)0x04000246 = 0x82;
        break;
    }
    func_02003690(data_0211e8e4[0]);
}
