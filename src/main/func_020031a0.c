#include "types.h"

extern const s16 data_02118774[];
extern s32 func_02002b60(s32, s32);

u16 func_020031a0(s32 a, s32 b)
{
    s32 num, base, flag, q;

    if (a > 0) {
        if (b > 0) {
            if (b > a) {
                num = a;
                base = 0;
                flag = 1;
            } else if (b < a) {
                num = b;
                b = a;
                base = 0x4000;
                flag = 0;
            } else {
                return 0x2000;
            }
        } else if (b < 0) {
            b = -b;
            if (b < a) {
                num = b;
                b = a;
                base = 0x4000;
                flag = 1;
            } else if (b > a) {
                num = a;
                base = 0x8000;
                flag = 0;
            } else {
                return 0x6000;
            }
        } else {
            return 0x4000;
        }
    } else if (a < 0) {
        a = -a;
        if (b < 0) {
            b = -b;
            if (b > a) {
                base = -0x8000;
                num = a;
                flag = 1;
            } else if (b < a) {
                base = -0x4000;
                num = b;
                b = a;
                flag = 0;
            } else {
                return 0xa000;
            }
        } else if (b > 0) {
            if (b < a) {
                base = -0x4000;
                num = b;
                b = a;
                flag = 1;
            } else if (b > a) {
                base = 0;
                num = a;
                flag = base;
            } else {
                return 0xe000;
            }
        } else {
            return 0xc000;
        }
    } else {
        if (b >= 0) {
            return 0;
        }
        return 0x8000;
    }
    if (b == 0) {
        return 0;
    }
    if (flag != 0) {
        q = func_02002b60(num, b);
        return base + data_02118774[q >> 5];
    }
    q = func_02002b60(num, b);
    return base - data_02118774[q >> 5];
}
