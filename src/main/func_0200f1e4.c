#include "types.h"
extern s32 func_0200ac9c(u32, u32, u32);
BOOL func_0200f1e4(u32 a) {
    return func_0200ac9c(5, (a << 8) & 0x7f00, 0) >= 0;
}
