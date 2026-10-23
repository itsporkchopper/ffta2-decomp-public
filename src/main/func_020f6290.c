#include "types.h"
extern struct { s8 b0; u8 pad; s16 h2; u16 h4; } data_0211e47c;
extern void func_020f6208(void);
u32 func_020f6290(void)
{
    if (data_0211e47c.h2 == -1) {
        func_020f6208();
        if (data_0211e47c.h2 == -1) return 0;
    }
    return (u16)data_0211e47c.h2;
}
