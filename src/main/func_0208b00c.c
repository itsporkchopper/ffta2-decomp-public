#include "types.h"
extern u16 *data_0212eea8;
extern s32 func_0208f048(void);
BOOL func_0208b00c(void)
{
    u32 v;
    if (func_0208f048() == 0) return 0;
    v = *data_0212eea8;
    if (v <= 0xc) return 0;
    if (v < 0x11) return 1;
    return 0;
}
