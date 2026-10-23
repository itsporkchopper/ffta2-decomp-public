#include "types.h"
typedef struct { u8 p0[0xc]; u32 : 2; u32 f : 1; } G;
extern G *data_0212eea8;
extern s32 func_0208f048();
void func_020904b4(u8 a)
{
    if (func_0208f048() == 0) return;
    data_0212eea8->f = a;
}
