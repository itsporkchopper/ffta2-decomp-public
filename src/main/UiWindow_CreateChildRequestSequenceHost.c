#include "types.h"

typedef struct { s32 f0; s32 callbackHost; s32 sequenceSpec; } UiChildRequestSequenceHostInitMessage;
extern void *UiObj_Create(s32, s32, void *, UiChildRequestSequenceHostInitMessage *);
extern void UiWindow_HandleChildRequestSequenceMessage(void);

void *UiWindow_CreateChildRequestSequenceHost(s32 callbackHost, s32 sequenceSpec)
{
    UiChildRequestSequenceHostInitMessage initMessage;
    initMessage.callbackHost = callbackHost;
    initMessage.sequenceSpec = sequenceSpec;
    return UiObj_Create(0, 0x230, UiWindow_HandleChildRequestSequenceMessage, &initMessage);
}
