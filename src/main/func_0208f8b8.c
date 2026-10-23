#include "types.h"
extern u8 *data_0212eea8;
extern s32 func_0208f048(void);
extern s32 func_0208ac30(void *);
BOOL func_0208f8b8(void)
{
    if (func_0208f048() == 0) return 1;
    return func_0208ac30(data_0212eea8 + 0x1c8) == 0;
}
