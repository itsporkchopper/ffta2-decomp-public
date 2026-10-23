#include "types.h"
typedef struct { u8 p0[7]; u8 f7, f8; } G;
extern G *data_0212eea8;
BOOL func_020904ec(u8 a, u8 b)
{
    data_0212eea8->f7 = a;
    data_0212eea8->f8 = b;
    return 1;
}
