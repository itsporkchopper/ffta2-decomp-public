#include "types.h"
typedef struct { u32 p0[3]; u32 f0c; u8 p1[0x20]; s32 f30; } G;
extern G *data_0212eea8;
extern s32 Map_IsInitialized();
BOOL func_0208fc00(s32 a)
{
    if (Map_IsInitialized() == 0) return 0;
    if (data_0212eea8->f30 != a) {
        if (data_0212eea8->f30 < 0x1000) {
            if (a >= 0x1000) data_0212eea8->f0c |= 0x80;
        }
        data_0212eea8->f30 = a;
    }
    return 1;
}
