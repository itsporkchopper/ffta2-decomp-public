#include "types.h"
extern void *UiObj_Create(s32, s32, void *, void *);
extern s32 MenuWidget_HandlePackedChoiceHostMessage();
void *MenuWidget_CreatePackedChoiceHost(u8 initialChoiceType, u32 choiceTable, u32 timedMessageHost)
{
    struct { u32 pad; void *initArgs; u32 pad2; } createMessage;
    struct { u8 initialChoiceType; u32 choiceTable; u32 timedMessageHost; } initArgs;
    initArgs.initialChoiceType = initialChoiceType;
    initArgs.choiceTable = choiceTable;
    initArgs.timedMessageHost = timedMessageHost;
    createMessage.initArgs = &initArgs;
    return UiObj_Create(0, 0x94, MenuWidget_HandlePackedChoiceHostMessage, &createMessage);
}
