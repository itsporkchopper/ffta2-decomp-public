#include "types.h"

typedef struct { u8 pad[0x9e]; s16 a9e; u8 pad2[2]; s16 aa2; s16 aa4; s16 aa6; s16 aa8; } MenuWidgetListPayloadIndexAccess;

extern u32 MenuWidget_GetListContentKind(u32 a);

static inline u32 calc(MenuWidgetListPayloadIndexAccess *indexState)
{
    if (indexState == 0) {
        return 0;
    }
    return indexState->a9e * (indexState->aa6 + indexState->aa4) + (indexState->aa8 + indexState->aa2);
}

u32 MenuWidget_GetListPayloadValue(u8 *window)
{
    MenuWidgetListPayloadIndexAccess *indexState;
    u32 payloadIndex;
    if (window == 0) {
        return 0;
    }
    indexState = *(MenuWidgetListPayloadIndexAccess **)(window + 0x1d8);
    if (indexState == 0) {
        return 0;
    }
    payloadIndex = calc(indexState);
    switch (MenuWidget_GetListContentKind(window[0x88])) {
    case 0:
        return ((u16 *)*(u32 *)(window + 0x90))[payloadIndex];
    case 1:
    case 2:
        return *(u8 *)(payloadIndex + *(u32 *)(window + 0x90));
    default:
        return 0;
    }
}
