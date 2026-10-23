#include "types.h"
typedef struct { u32 a, b, c, d; } E;
extern E data_021298e8[];
extern s32 func_02020000(u32 a);
extern void func_0201ffe8(u32 a);
s32 func_0204a204(u32 i)
{
    s32 r = func_02020000(data_021298e8[i].a);
    if (r != 0) {
        func_0201ffe8(data_021298e8[i].a);
        data_021298e8[i].a = 0;
    }
    return r;
}
