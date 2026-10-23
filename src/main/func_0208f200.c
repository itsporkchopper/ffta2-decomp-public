#include "types.h"
extern u16 *data_0212eea8;
extern s32 func_0208f048(void);
BOOL func_0208f200(void)
{
    if (func_0208f048() == 0) return 0;
    return *data_0212eea8 == 0x10;
}
