#include "types.h"
typedef struct { u32 p0[3]; u32 f0c; u8 p1[0x14]; s16 f24, f26; } G;
extern G *data_0212eea8;
extern s32 Map_IsInitialized();
extern s32 func_020d6128();
s32 func_0208fc84(s32 a, s16 b, s16 c)
{
    if (Map_IsInitialized() == 0) return 0;
    switch (a) {
    case 0:
        if (data_0212eea8->f24 == b && data_0212eea8->f26 == c) break;
        data_0212eea8->f24 = b;
        data_0212eea8->f26 = c;
        data_0212eea8->f0c |= 0x80;
        break;
    case 1:
    case 2:
        return func_020d6128(a, b, c);
    }
    return 1;
}
