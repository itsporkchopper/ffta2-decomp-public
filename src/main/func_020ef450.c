#include "types.h"
extern u8 *func_02083348(void);
u8 func_020ef450(void)
{
    s32 v = func_02083348()[0x40];
    return (v - 1) / 20 + 1;
}
