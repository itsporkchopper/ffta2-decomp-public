#include "types.h"
typedef struct {
    u32 f0, f4, f8, fc, f10;
    s16 f14, f16, f18;
    u8 f1a, f1b;
    u32 f1c, f20, f24;
    u8 pad[0x48 - 0x28];
    u32 g0 : 1;
    u32 g1 : 1;
    u32 g2 : 1;
    u32 g3 : 1;
    u32 g4 : 1;
    u32 gpad : 27;
    u16 h4c;
    u8 textPanelId;
    u8 b4f;
    u32 host;
} MenuWidgetMessageIndexRequestStorage;
extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern u32 UiWindow_CreateChoiceRequest(void *p);
extern void UiWindow_OpenRequest(void);

u32 MenuWidget_SubmitMessageIndexRequest(u32 host, u32 mode, u16 h)
{
    MenuWidgetMessageIndexRequestStorage requestStorage;
    u32 indexRequest;
    MI_CpuFill8(&requestStorage, 0, 0x54);
    requestStorage.host = host;
    requestStorage.h4c = h;
    requestStorage.textPanelId = 0x20;
    MI_CpuFill8(&requestStorage, 0, 0x4c);
    requestStorage.f24 = 0;
    requestStorage.f4 = 3;
    requestStorage.f8 = 3;
    requestStorage.f10 = 2;
    requestStorage.fc = 0;
    requestStorage.f16 = 3;
    requestStorage.f1a = 6;
    requestStorage.f20 = 0;
    requestStorage.f1b = 0;
    requestStorage.g1 = 1;
    requestStorage.g2 = 1;
    requestStorage.g4 = 1;
    switch (mode) {
    case 0:
        requestStorage.f18 = 0x90;
        break;
    case 1:
        requestStorage.f18 = 0x90;
        break;
    }
    indexRequest = UiWindow_CreateChoiceRequest(&requestStorage);
    UiWindow_OpenRequest();
    return indexRequest;
}
