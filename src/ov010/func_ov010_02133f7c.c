#include "types.h"

extern s32 Language_GetResourceIndex(void);

u32 func_ov010_02133f7c(void)
{
    switch (Language_GetResourceIndex()) {
    case 0:
        return 0;
    case 1:
        return 0;
    case 2:
        return 1;
    case 3:
        return 2;
    default:
        return 0;
    }
}
