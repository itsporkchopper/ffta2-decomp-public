#include "types.h"
#pragma opt_common_subs off
typedef struct {
    u32 f0, f4, f8, fc;
    s16 f10, f12;
    u8 f14, f15;
    u16 pad16;
    u32 f18, f1c;
    u32 g0 : 1;
    u32 g1 : 1;
    u32 g2 : 1;
    u32 g3 : 1;
    u32 pad : 28;
    s16 messageId, f26;
    u32 host, f2c;
    u32 d : 2;
    u32 e : 1;
    u32 pad2 : 29;
} MenuWidgetIndexedMessageRequestStorage;
extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern u32 UiWindow_CreateMessageRequest(void *p);
extern void UiWindow_OpenRequest(void);
extern void UiTextPanel_SetGroupOffset(u32 a, u32 b, u32 c);
extern void UiTextPanel_Show(u32 a, u32 b, u32 c, u32 d);
extern u8 MenuWidget_CalculateMessageRequestWidth(u32 a, u32 b);

u32 MenuWidget_CreateIndexedMessageRequest(u8 *host, u32 mode, u16 messageId)
{
    MenuWidgetIndexedMessageRequestStorage requestStorage;
    u32 messageRequest;
    MI_CpuFill8(&requestStorage, 0, 0x34);
    requestStorage.host = (u32)host;
    requestStorage.messageId = messageId;
    MI_CpuFill8(&requestStorage, 0, 0x24);
    requestStorage.f1c = 1;
    requestStorage.f1c = 1;
    requestStorage.g1 = 1;
    requestStorage.fc = 0;
    requestStorage.f8 = 1;
    requestStorage.f18 = 0;
    requestStorage.f0 = 0;
    requestStorage.fc = 0;
    requestStorage.f18 = 0;
    requestStorage.f1c = 1;
    requestStorage.f10 = 0x7fff;
    requestStorage.f4 = 2;
    requestStorage.f8 = 1;
    requestStorage.f0 = 0;
    requestStorage.f12 = -24;
    requestStorage.g3 = 1;
    switch (mode) {
    case 0:
        requestStorage.f14 = MenuWidget_CalculateMessageRequestWidth(0xa7f8, 0x41);
        if (requestStorage.f14 < 0xf8) {
            requestStorage.f14 = 0xf8;
        }
        requestStorage.f15 = 0x38;
        break;
    case 1:
        requestStorage.f14 = MenuWidget_CalculateMessageRequestWidth(0xa410, 0x48);
        if (requestStorage.f14 < 0xf8) {
            requestStorage.f14 = 0xf8;
        }
        requestStorage.f15 = 0x38;
        break;
    }
    messageRequest = UiWindow_CreateMessageRequest(&requestStorage);
    UiWindow_OpenRequest();
    UiTextPanel_SetGroupOffset(0, 0, 0);
    UiTextPanel_SetGroupOffset(2, 0, 0xad);
    UiTextPanel_Show(0, 0x20, 0x23de, 0);
    return messageRequest;
}
