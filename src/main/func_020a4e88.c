#include "types.h"
extern struct { s16 f0; s16 pad; u16 pad2; u16 pad3; u16 *f8; } data_0212f27c;
u16 func_020a4e88(s32 a)
{
    if (a >= data_0212f27c.f0 || a < 0) return 0;
    return data_0212f27c.f8[a];
}
