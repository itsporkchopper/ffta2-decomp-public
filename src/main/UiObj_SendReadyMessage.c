#include "types.h"

typedef struct {
    s32 messageId, b, c;
} UiReadyMessage;

extern s32 UiObj_CallHandler(void *o, UiReadyMessage *v);

s32 UiObj_SendReadyMessage(void *receiver, s32 b, s32 c)
{
    UiReadyMessage message;
    message.messageId = 7;
    message.b = b;
    message.c = c;
    return UiObj_CallHandler(receiver, &message);
}
