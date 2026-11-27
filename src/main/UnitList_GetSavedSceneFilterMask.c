#include "types.h"

typedef struct { u32 p0 : 14; s32 f14 : 1; } F;

extern F *func_020bca7c(void);

u8 UnitList_GetSavedSceneFilterMask(void)
{
    return func_020bca7c()->f14 ? 7 : 3;
}
