#include "types.h"

extern u8 data_0211ca8c[];
extern s32 UiTexture_FindByName(void *);

s32 UiTexture_FindWindowTitle(void)
{
    return UiTexture_FindByName(data_0211ca8c);
}
