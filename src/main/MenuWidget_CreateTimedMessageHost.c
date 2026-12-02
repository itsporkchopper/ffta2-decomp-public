#include "types.h"
extern void *UiObj_Create(s32, s32, void *, void *);
extern s32 MenuWidget_HandleTimedMessageHostMessage();
void *MenuWidget_CreateTimedMessageHost(u8 presetIndex, u32 options)
{
    struct { u32 pad; void *initArgs; u32 pad2; } createMessage;
    struct { u8 presetIndex; u32 options; } initArgs;
    initArgs.presetIndex = presetIndex;
    initArgs.options = options;
    createMessage.initArgs = &initArgs;
    return UiObj_Create(0, 0xa0, MenuWidget_HandleTimedMessageHostMessage, &createMessage);
}
