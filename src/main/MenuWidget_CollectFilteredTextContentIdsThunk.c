#include "types.h"
extern s32 MenuWidget_CollectFilteredTextContentIds(u32 filterMask, u8 *textContentIdsOut, s32 maxCount);
s32 MenuWidget_CollectFilteredTextContentIdsThunk(u32 filterMask, u8 *textContentIdsOut, s32 maxCount)
{
    return MenuWidget_CollectFilteredTextContentIds(filterMask, textContentIdsOut, maxCount);
}
