#include "types.h"
typedef struct { u32 p0[3]; u32 f0c; u8 p1[0x20]; s32 f30; } G;
extern G *data_0212eea8;
extern s32 func_0208f048();
s32 func_0208fc5c(void)
{
    if (func_0208f048() != 0) {
        return data_0212eea8->f30;
    }
    return 0;
}
