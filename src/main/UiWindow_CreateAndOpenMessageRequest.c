#include "ui_sequence_request.h"

struct UiRequestOpenStatePrefixView;

extern void *UiWindow_CreateMessageRequest(u32 requestCreationData);
extern void UiWindow_OpenRequest(struct UiRequestOpenStatePrefixView *request);

u32 UiWindow_CreateAndOpenMessageRequest(UiSequenceCreationArguments *arguments)
{
    void *request = UiWindow_CreateMessageRequest(arguments->requestCreationData);
    UiWindow_OpenRequest((struct UiRequestOpenStatePrefixView *)request);
    return (u32)request;
}
