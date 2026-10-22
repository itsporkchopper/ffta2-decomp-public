#include "types.h"

extern u8 data_ov007_02142970;
extern void func_020f5ee4(u32);
extern void func_020f5fc0(u32);

void func_ov007_0213c9ec(u8 *o)
{
    if (data_ov007_02142970 != 0) {
        return;
    }
    switch (o[0x84]) {
    case 0:
        func_020f5ee4(*(u16 *)(o + 0x86) & 0xff);
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 8:
    case 9:
        break;
    case 7:
        func_020f5fc0(*(u16 *)(o + 0x86) & 0xff);
        return;
    default:
        return;
    }
}
