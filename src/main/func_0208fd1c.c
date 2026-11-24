#include "types.h"
typedef struct { u8 p0[0x34]; s16 f34; } G;
extern G *gMapControl;
extern s32 Map_IsInitialized();
extern s32 func_020d6150();
s32 func_0208fd1c(s32 a, s16 b)
{
    if (Map_IsInitialized() == 0) return 0;
    switch (a) {
    case 0:
        gMapControl->f34 = b;
        break;
    case 1:
    case 2:
        return func_020d6150(a, b);
    }
    return 1;
}
