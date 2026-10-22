#include "types.h"

extern u8 *func_020cb288(u32 id);
extern BOOL func_ov007_02133368(u32 a, u32 key);

u32 func_ov007_021333f4(u32 a, u32 id)
{
    u8 *p = func_020cb288(id);
    if (p == 0) {
        return 4;
    }
    if (a == 0) {
        return 4;
    }
    if (func_ov007_02133368(a, p[0x2f])) {
        return 1;
    }
    if (func_ov007_02133368(a, p[0x30])) {
        return 1;
    }
    if (func_ov007_02133368(a, p[0x31])) {
        return 2;
    }
    if (func_ov007_02133368(a, p[0x32])) {
        return 2;
    }
    return 0;
}
