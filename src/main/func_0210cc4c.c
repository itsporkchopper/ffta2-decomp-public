#include "types.h"

extern s32 func_0210cb84(void *o, void *r);

s32 func_0210cc4c(u8 *o, void *r)
{
    if (o == 0) return 0;
    switch (o[0x7c]) {
    case 0x13:
        return func_0210cb84(o, r);
    case 0x14:
    case 0x15:
        break;
    }
    return 0;
}
