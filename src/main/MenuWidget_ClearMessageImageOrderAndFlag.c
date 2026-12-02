#include "types.h"
extern u8 *MenuWidget_GetMessageImageOrderStorage(u32 messageImageId);
extern void SaveData_SetFlag(u32 flagIndex, u32 flagValue);
void MenuWidget_ClearMessageImageOrderAndFlag(u32 messageImageId)
{
    u8 *messageImageOrderStorage = MenuWidget_GetMessageImageOrderStorage(messageImageId);
    u32 i;
    u32 clearedOrder = *messageImageOrderStorage;
    if (clearedOrder != 0) {
        i = 0;
        *messageImageOrderStorage = 0;
        goto cond;
body:
        {
            u8 *otherOrderStorage = MenuWidget_GetMessageImageOrderStorage((u16)i);
            u32 otherOrder = *otherOrderStorage;
            if (otherOrder != 0) {
                if (otherOrder > clearedOrder) *otherOrderStorage = otherOrder - 1;
            }
            i++;
        }
cond:
        if ((s32)i < 0x80) goto body;
    }
    SaveData_SetFlag((u16)(messageImageId + 0x204), 0);
}
