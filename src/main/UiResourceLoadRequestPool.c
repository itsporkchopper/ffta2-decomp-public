#include "types.h"

typedef struct {
    void *fileEntry;
    void *payload;
    u8 state;
    u8 previousState;
    u8 requestKind;
    u8 stateByte;
    u8 textureFlags;
    u8 reserved[3];
    void *completionTarget;
    void *destinationTexture;
} UiResourceLoadRequestStorage;

UiResourceLoadRequestStorage gUiResourceLoadRequests[0x14];
