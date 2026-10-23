#include "types.h"
extern u32 func_020b59a8(u32 a, u32 b, u32 c);
extern u32 func_020850f8(u32 a, u32 b, u32 c);
u32 func_020badd4(u32 x) {
    return func_020850f8((u16)func_020b59a8(0, x, 0x4d), 0, 0);
}
