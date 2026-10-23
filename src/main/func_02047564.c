#include "types.h"
void func_02047564(s32 d, s8 *x, s8 *y)
{
    *x = 0;
    *y = 0;
    switch (d) {
    case 0: *y = 1; break;
    case 1: *x = -1; break;
    case 2: *x = 1; break;
    case 3: *y = -1; break;
    }
}
