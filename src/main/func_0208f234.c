#include "types.h"
extern u16 *data_0212eea8;
extern s32 func_0208f048(void);
extern s32 func_0208f200(void);
void func_0208f234(void)
{
    if (func_0208f048() == 0) return;
    if (func_0208f200() == 0) return;
    *data_0212eea8 = 0x11;
}
