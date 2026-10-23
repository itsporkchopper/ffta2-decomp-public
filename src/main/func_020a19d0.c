#include "types.h"
extern u32 data_0211cf30;
extern struct { u32 pad[2]; u32 f8; } data_0212f048;
void func_020a19d0(u32 a, u32 n) {
    data_0211cf30 = a;
    data_0212f048.f8 = a + n;
}
