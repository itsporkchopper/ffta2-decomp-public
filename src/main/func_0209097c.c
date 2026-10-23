#include "types.h"
typedef struct { u8 pad[0xd4]; u32 fd4, fd8, fdc; } G;
extern G *data_0212eea8;
extern s32 func_0208f200();
BOOL func_0209097c(u32 *a, u32 *b)
{
    if (func_0208f200() == 0) return 0;
    if (a != 0) *a = data_0212eea8->fd4 + data_0212eea8->fd8;
    if (b != 0) *b = data_0212eea8->fdc - data_0212eea8->fd8;
    return 1;
}
