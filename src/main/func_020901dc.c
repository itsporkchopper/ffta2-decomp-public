#include "types.h"
typedef struct { u8 p0[0xf4]; void *fF4; } G;
typedef struct { u32 f0; u32 f4; } E;
extern G *data_0212eea8;
extern s32 func_0208b00c();
extern E *func_0208b124();
BOOL func_020901dc(s32 a, s32 b)
{
    E *e;
    if (func_0208b00c() == 0) return 0;
    e = func_0208b124(data_0212eea8->fF4, a, b);
    if (e == 0) return 0;
    return (e->f4 & 0x80000000) == 0;
}
