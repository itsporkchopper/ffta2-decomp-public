#include "types.h"

extern u8 data_0211ca8c[];
extern s32 UiTexture_FindByName(void *);

s32 func_02085850(void)
{
    return UiTexture_FindByName(data_0211ca8c);
}
