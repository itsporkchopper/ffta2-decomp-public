#include "types.h"

typedef struct {
    s32 messageId, eventCode, eventValue;
} UiControlMessageAccess;

extern s32 UiObj_CallHandler(void *object, UiControlMessageAccess *message);

s32 UiObj_SendControlEvent(void *receiver, s32 eventCode, s32 eventValue)
{
    UiControlMessageAccess message;
    message.messageId = 13;
    message.eventCode = eventCode;
    message.eventValue = eventValue;
    return UiObj_CallHandler(receiver, &message);
}
