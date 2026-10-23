#include "types.h"
extern struct { s8 b0; u8 pad; s16 h2; u16 h4; } data_0211e47c;
extern void func_020f62d4(void);
u32 func_020f638c(void)
{
    if (data_0211e47c.b0 == -1) {
        func_020f62d4();
        if (data_0211e47c.b0 == -1) return 0;
    }
    return (u8)data_0211e47c.b0;
}
