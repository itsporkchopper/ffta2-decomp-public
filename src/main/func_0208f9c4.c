#include "types.h"
typedef struct { u32 p[3]; u32 f0c; } G;
extern G *data_0212eea8;
extern s32 func_0208f048(void);
void func_0208f9c4(u32 a)
{
    if (func_0208f048() == 0) return;
    data_0212eea8->f0c = (data_0212eea8->f0c & ~1) | (a & 1);
    if (a != 0) data_0212eea8->f0c |= 0x80;
}
