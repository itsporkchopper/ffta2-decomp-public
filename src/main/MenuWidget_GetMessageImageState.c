#include "entry_data.h"
extern u8 *MenuWidget_GetMessageImageOrderStorage(u32 messageImageId);
extern s32 SaveData_GetFlag(u32 flagIndex);
extern s32 MenuWidget_EvaluateMessageImageConditions(u32 messageImageId);
s32 MenuWidget_GetMessageImageState(u32 messageImageId)
{
    MenuMessageImageRecord *messageImage;
    u8 *messageImageOrderStorage;
    if (messageImageId >= 0x80) return 0;
    messageImage = SystemData_GetMenuMessageImageRecord(messageImageId);
    messageImageOrderStorage = MenuWidget_GetMessageImageOrderStorage(messageImageId);
    if (messageImageOrderStorage == 0) return 0;
    if (SaveData_GetFlag((u16)(messageImageId + 0x204)) != 0) {
        if (messageImage->flags.keepsDoneState != 0) return 3;
    }
    if (messageImageOrderStorage[0] != 0) return 1;
    if (MenuWidget_EvaluateMessageImageConditions(messageImageId) != 1) return 0;
    return 2;
}
