#include "types.h"
extern u8 *func_020c2910(u32 o, u32 x, u32 y);
u32 Battle_QueryAiGridCell(u32 o, u32 k, u32 x, u32 y)
{
    u8 *a;
    switch (k) {
    case 0:
        return func_020c2910(o, x, y)[0];
    case 1:
        return func_020c2910(o, x, y)[1];
    case 2:
        a = func_020c2910(o, x, y);
        return a[1] - func_020c2910(o, x, y)[0];
    case 3:
        return func_020c2910(o, x, y)[2];
    }
    return 0;
}
