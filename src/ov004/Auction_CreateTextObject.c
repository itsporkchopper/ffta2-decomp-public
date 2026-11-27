#include "types.h"
typedef struct { u16 xPixels; u16 yPixels; u16 f4; u8 f6; u8 f7; u32 messageString; u8 fc; u8 fd; u8 fe[2]; u32 f10; u32 f14; u32 f18; u16 f1c; u8 pad[0x28 - 0x1e]; } S;
extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern u32 Text_ResolveSubstitution(u32 a, u32 *b);
extern void Msg_GetString(u16 a, u32 *b, u32 *c);
extern u32 Obj_CreateTileText(S *s);
u32 Auction_CreateTextObject(u32 messageSelector, u32 gridX, u32 gridY) {
    S descriptor;
    MI_CpuFill8(&descriptor, 0, 0x28);
    descriptor.f18 = 1;
    descriptor.f10 = 0;
    descriptor.xPixels = gridX * 8;
    descriptor.yPixels = gridY * 8;
    descriptor.f4 = 0;
    descriptor.f6 = 0;
    if (messageSelector == 1) {
        descriptor.messageString = Text_ResolveSubstitution(messageSelector, 0);
    } else {
        Msg_GetString(messageSelector, &descriptor.messageString, &descriptor.f14);
        descriptor.f1c = messageSelector;
    }
    descriptor.fc = 0;
    descriptor.fd = 0;
    descriptor.f10 = 0;
    descriptor.f18 = 1;
    return Obj_CreateTileText(&descriptor);
}
