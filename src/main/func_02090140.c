#include "types.h"
typedef struct { u8 p0[0x10]; u8 f10, f11; } G;
extern G *data_0212eea8;
extern s32 func_0208b00c();
BOOL func_02090140(u8 *a, u8 *b)
{
    if (func_0208b00c() == 0) return 0;
    *a = data_0212eea8->f10;
    *b = data_0212eea8->f11;
    return 1;
}
