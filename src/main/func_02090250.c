#include "types.h"
typedef struct { u8 p0[0xf4]; void *fF4; } G;
extern G *data_0212eea8;
extern s32 func_0208b00c();
extern u8 *func_0208b124();
u8 func_02090250(s32 a, s32 b)
{
    u8 *e;
    if (func_0208b00c() == 0) return 0;
    e = func_0208b124(data_0212eea8->fF4, a, b);
    if (e == 0) return 0;
    return *e;
}
