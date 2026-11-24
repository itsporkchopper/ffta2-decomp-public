#include "types.h"

extern const s16 gFxAtanIndexTable[];
extern s32 FX_Div(s32, s32);

u16 FX_Atan2Idx(s32 a, s32 b)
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
        q = FX_Div(num, b);
        return base + gFxAtanIndexTable[q >> 5];
    }
    q = FX_Div(num, b);
    return base - gFxAtanIndexTable[q >> 5];
}
