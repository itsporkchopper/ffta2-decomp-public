#include "ui_sequence_request.h"

struct UiRequestOpenStatePrefixView;

extern u32 UiWindow_CreateChoiceRequest(u32 requestCreationData);
extern void UiWindow_OpenRequest(struct UiRequestOpenStatePrefixView *request);

u32 UiWindow_CreateAndOpenChoiceRequest(UiSequenceCreationArguments *arguments)
{
    u32 requestHandle = UiWindow_CreateChoiceRequest(arguments->requestCreationData);
    UiWindow_OpenRequest((struct UiRequestOpenStatePrefixView *)requestHandle);
    return requestHandle;
}
