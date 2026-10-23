#include "types.h"
typedef struct { u8 pad[8]; u8 f8; } Q;
typedef struct { u32 pad[3]; s32 a : 9; s32 f : 1; u8 pad2[0xfc - 0x10 + 0xc]; Q *q; } G;
extern G *data_0212eea8;
extern s32 func_0208f200();
BOOL func_02090f08(void)
{
    if (func_0208f200() == 0) return 0;
    if (data_0212eea8->f == 0) return 0;
    if (data_0212eea8->q == 0) return 0;
    return data_0212eea8->q->f8 != 0;
}
