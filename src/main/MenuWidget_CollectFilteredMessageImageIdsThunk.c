#include "types.h"
extern s32 MenuWidget_CollectFilteredMessageImageIds(u32 filterMask, u8 *messageImageIdsOut, s32 maxCount);
s32 MenuWidget_CollectFilteredMessageImageIdsThunk(u32 filterMask, u8 *messageImageIdsOut, s32 maxCount)
{
    return MenuWidget_CollectFilteredMessageImageIds(filterMask, messageImageIdsOut, maxCount);
}
