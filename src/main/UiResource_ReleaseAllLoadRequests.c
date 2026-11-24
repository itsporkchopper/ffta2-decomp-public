#include "types.h"
typedef struct { u8 pad[0x18]; } UiLoadRequestStorage;
extern UiLoadRequestStorage gUiResourceLoadRequests[];
extern void UiResource_ReleaseLoadRequest(UiLoadRequestStorage *);
void UiResource_ReleaseAllLoadRequests(void) {
    UiLoadRequestStorage *request = gUiResourceLoadRequests;
    s32 i = 0;
    goto cond;
body:
    UiResource_ReleaseLoadRequest(request);
    i++;
    request++;
cond:
    if (i < 0x14) goto body;
}
