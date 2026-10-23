#include "types.h"
typedef struct { u32 pad[3]; u32 a : 9; u32 f : 1; } G;
extern G *data_0212eea8;
extern s32 func_0208f200();
void func_02090ed0(u8 v)
{
    if (func_0208f200() == 0) return;
    data_0212eea8->f = v;
}
