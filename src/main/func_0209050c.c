#include "types.h"
typedef struct { u8 p0[7]; u8 f7, f8; } G;
extern G *data_0212eea8;
extern s32 func_0208b00c();
BOOL func_0209050c(u8 *a, u8 *b)
{
    if (func_0208b00c() == 0) return 0;
    *a = data_0212eea8->f7;
    *b = data_0212eea8->f8;
    return 1;
}
