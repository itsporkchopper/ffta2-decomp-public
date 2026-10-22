#include "types.h"
BOOL func_0200ac78(u32 a, u32 b) {
    u32 *m = (u32 *)0x27ffc00;
    return (m[0xe2 + b] & (1 << a)) != 0;
}
