#include "types.h"
extern s32 MenuWidget_CollectFilteredMessageImageIds(u32, s32, s32);
BOOL MenuWidget_HasMessageImageMatchingFilter(u32 x)
{
    return MenuWidget_CollectFilteredMessageImageIds(x, 0, 1) == 1;
}
