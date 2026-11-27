#include "types.h"
extern s32 MenuWidget_CollectFilteredTextContentIds(u32, s32, s32);
BOOL func_020f5e98(u32 x)
{
    return MenuWidget_CollectFilteredTextContentIds(x, 0, 1) == 1;
}
