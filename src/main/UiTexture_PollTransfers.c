#include "types.h"
#pragma opt_strength_reduction off
typedef struct { s32 a; s32 b; } UiTransferPair;
typedef struct { u8 pad[0xc]; u16 fc; u8 pad2[0xa]; s32 loadRequest; u8 pad3[0x18]; s32 f34; u8 pad4[4]; UiTransferPair e[8]; s32 f7c; s32 f80; } UiTextureTransferView;
extern s32 GraphicsTransferQueue_ContainsTransfer(s32, s32);
s32 UiTexture_PollTransfers(UiTextureTransferView *texture) {
    UiTransferPair *transfers;
    UiTransferPair *transfer;
    s32 i;
    s32 a, b;
    if (texture == 0) {
        return 1;
    }
    a = texture->f7c;
    b = texture->f80;
    if (a != 0 && b != -1) {
        if (GraphicsTransferQueue_ContainsTransfer(a, b) != 0) {
            return 0;
        }
    }
    i = 0;
    texture->f34 = i;
    texture->f7c = i;
    transfers = texture->e;
    goto cond;
body:
    transfer = &transfers[i];
    a = transfer->b;
    b = transfers[i].a;
    if (a != 0 && b != -1) {
        if (GraphicsTransferQueue_ContainsTransfer(a, b) != 0) {
            return 0;
        }
    }
    transfer->b = 0;
    i++;
cond:
    if (i < 8) goto body;
    texture->fc |= 4;
    texture->loadRequest = 0;
    return 1;
}
