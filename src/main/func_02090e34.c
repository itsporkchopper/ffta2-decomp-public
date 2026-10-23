#include "types.h"
typedef struct { u8 pad[0xc4]; s32 b0 : 1; s32 b1 : 1; s32 b2 : 1; s32 b3 : 1; } G;
extern G *data_0212eea8;
extern s32 func_0208f200();
extern s32 func_0209010c();
BOOL func_02090e34(void)
{
    if (func_0208f200() == 0) return 0;
    if (data_0212eea8->b2 == 0) return 0;
    if (data_0212eea8->b3 != 0 || func_0209010c() != 0) return 1;
    return 0;
}
