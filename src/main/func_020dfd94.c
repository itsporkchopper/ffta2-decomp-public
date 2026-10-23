#include "types.h"

extern u8 *data_02131644[];

s32 func_020dfd94(void)
{
    u8 *p = data_02131644[10];

    if (p == 0) return 0;
    switch (p[0x7c]) {
    case 0: return 1;
    case 1: return 3;
    case 2: return 4;
    case 3: return 5;
    default: return 0;
    }
}
