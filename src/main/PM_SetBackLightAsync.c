#include "types.h"

extern u32 PM_SendUtilityCommandAsync(u32, u32, u32);

u32 PM_SetBackLightAsync(u32 a, u32 b, u32 c, u32 d)
{
    u32 v = 0;
    if (a == 0) {
        if (b == 1) {
            v = 6;
        }
        if (b == 0) {
            v = 7;
        }
    } else if (a == 1) {
        if (b == 1) {
            v = 4;
        }
        if (b == 0) {
            v = 5;
        }
    } else if (a == 2) {
        if (b == 1) {
            v = 8;
        }
        if (b == 0) {
            v = 9;
        }
    }
    if (v == 0) {
        return 0xffff;
    }
    return PM_SendUtilityCommandAsync(v, c, d);
}
