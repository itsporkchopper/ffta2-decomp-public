#include "types.h"

#define HI(x) (*(1 + (s32 *)&(x)))
#define LO(x) (*(u32 *)&(x))

s32 func_02017a68(double x)
{
    switch (HI(x) & 0x7ff00000) {
    case 0:
        if ((HI(x) & 0xfffff) == 0 && LO(x) == 0) {
            return 3;
        }
        return 5;
    case 0x7ff00000:
        if ((HI(x) & 0xfffff) == 0 && LO(x) == 0) {
            return 2;
        }
        return 1;
    default:
        return 4;
    }
}
