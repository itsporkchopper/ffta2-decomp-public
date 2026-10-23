#include "types.h"
extern s16 data_0213163c;
extern s16 data_0213163e;
s32 func_020d7770(s16 *p)
{
    s32 dy = p[1] - data_0213163c;
    s32 dx = p[0] - data_0213163e;
    if (dy <= 0) {
        if (dx > 0) {
            return 1;
        }
        return 0;
    }
    if (dx > 0) {
        return 2;
    }
    return 3;
}
