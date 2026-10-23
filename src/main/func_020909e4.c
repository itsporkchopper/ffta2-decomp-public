#include "types.h"
typedef struct { u8 pad[0xe0]; u16 e0, e2, e4; } G;
extern G *data_0212eea8;
extern s32 func_0208f200();
BOOL func_020909e4(u32 *a, u32 *b)
{
    if (func_0208f200() == 0) return 0;
    if (a != 0) *a = data_0212eea8->e0 + data_0212eea8->e2;
    if (b != 0) *b = data_0212eea8->e4 - data_0212eea8->e2;
    return 1;
}
