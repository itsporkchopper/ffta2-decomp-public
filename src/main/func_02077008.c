#include "types.h"
extern const u16 data_0211a178[];
extern u32 func_0201eb88(u32 a);
u16 func_02077008(void)
{
    return data_0211a178[func_0201eb88(0) & 7];
}
