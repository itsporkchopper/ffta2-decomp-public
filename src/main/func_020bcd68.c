#include "types.h"
extern u8 *func_020bcbc8(void);
u32 func_020bcd68(u32 a) {
    u8 *p = func_020bcbc8();
    return p[a & 7];
}
