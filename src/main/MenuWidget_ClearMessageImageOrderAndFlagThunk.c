#include "types.h"
extern s32 MenuWidget_ClearMessageImageOrderAndFlag(u32 messageImageId);
s32 MenuWidget_ClearMessageImageOrderAndFlagThunk(u32 messageImageId)
{
    return MenuWidget_ClearMessageImageOrderAndFlag(messageImageId);
}
