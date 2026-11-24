#include "types.h"
typedef struct { s32 fileEntry; s32 buffer; u8 state; u8 pad[0xf]; } UiLoadRequestView;
typedef struct { u8 pad[0x18]; UiLoadRequestView *loadRequest; } UiTextureRequestView;
extern UiLoadRequestView gUiResourceLoadRequests[];
s32 UiTexture_IsLoadRequestInactive(s32 o) {
    UiLoadRequestView *request = gUiResourceLoadRequests;
    UiLoadRequestView *savedRequest;
    if (o == 0) {
        return 1;
    }
    savedRequest = ((UiTextureRequestView *)o)->loadRequest;
    if (savedRequest == 0) {
        return 1;
    }
    o = 0;
    goto cond;
body:
    if (savedRequest == request) {
        if (request->state == 0) {
            return 1;
        }
        return 0;
    }
    o++;
    request++;
cond:
    if (o < 0x14) goto body;
    return 1;
}
