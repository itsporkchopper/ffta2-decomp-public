#include "types.h"

typedef struct {
    u32 f0;
    u32 f4;
    u32 f8;
    u32 fc;
    u16 f10;
    u16 f12;
    u32 f14;
    u32 f18;
    u32 f1c;
    u32 a20 : 1;
    u32 b20 : 2;
    u32 c20 : 1;
    u16 f24;
    u16 pad26;
    void *f28;
    u32 f2c;
    u32 a30 : 1;
} NameEntryCommitMessageRequest;

extern void MI_CpuFill8(void *, u32, u32);
extern u32 UiWindow_CreateMessageRequest(void *);
extern void UiWindow_OpenRequest(void);
extern void NameEntry_SetInputBlocked(void *, u32);

void NameEntry_BeginCommitMessage(u8 *window)
{
    NameEntryCommitMessageRequest messageRequest;
    MI_CpuFill8(&messageRequest, 0, 0x34);
    messageRequest.f28 = window;
    switch (window[0x85]) {
    case 0:
        messageRequest.f24 = 0x90c2;
        break;
    case 1:
        messageRequest.f24 = 0x90c3;
        break;
    }
    messageRequest.a30 = 1;
    MI_CpuFill8(&messageRequest, 0, 0x24);
    messageRequest.f0 = 1;
    messageRequest.fc = 0;
    messageRequest.f18 = 0;
    messageRequest.f1c = 1;
    messageRequest.f10 = 0x7fff;
    messageRequest.f12 = 0x7fff;
    messageRequest.f4 = 0;
    messageRequest.f8 = 1;
    messageRequest.f0 = 1;
    messageRequest.c20 = 1;
    messageRequest.a20 = 1;
    *(u32 *)(window + 0x1f8) = UiWindow_CreateMessageRequest(&messageRequest);
    UiWindow_OpenRequest();
    *(u16 *)(window + 0x8a) = 0;
    NameEntry_SetInputBlocked(window, 1);
    window[0x84] = 3;
}
