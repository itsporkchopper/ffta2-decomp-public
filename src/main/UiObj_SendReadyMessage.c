#include "types.h"

typedef struct {
    s32 messageId, argument0, argument1;
} UiReadyMessage;

extern s32 UiObj_CallHandler(void *object, UiReadyMessage *message);

s32 UiObj_SendReadyMessage(void *receiver, s32 argument0, s32 argument1)
{
    UiReadyMessage message;
    message.messageId = 7;
    message.argument0 = argument0;
    message.argument1 = argument1;
    return UiObj_CallHandler(receiver, &message);
}
