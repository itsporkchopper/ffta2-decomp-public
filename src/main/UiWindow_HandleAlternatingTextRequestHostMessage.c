#include "types.h"

typedef union Fl {
    struct { u32 a : 1; u32 b : 1; u32 pad1 : 1; u32 c : 1; } x;
    u32 raw;
} Fl;

typedef struct AlternatingTextRequestHostView {
    u8 pad0[0x7c];
    u16 messageId;
    u8 activeRequestIndex;
    u8 pad7f;
    s32 firstTextRequestAddress;
    s32 secondTextRequestAddress;
} AlternatingTextRequestHostView;

typedef struct AlternatingTextRequestHostRegistryPrefixView {
    u8 pad[0x1c];
    AlternatingTextRequestHostView *alternatingTextRequestHost;
} AlternatingTextRequestHostRegistryPrefixView;

typedef struct AlternatingTextRequestParametersView {
    s32 sizeMode;
    s32 verticalAnchorMode;
    s32 transitionMode;
    s32 frameStyle;
    s16 xPlacementOperand;
    s16 yPlacementOperand;
    u8 widthOperandPixels;
    u8 heightPixels;
    s32 titleSelector;
    s32 f1c;
    Fl creationControl;
    u16 initialMessageId;
    AlternatingTextRequestHostView *requestHost;
} AlternatingTextRequestParametersView;

extern AlternatingTextRequestHostRegistryPrefixView gUiWindows;

extern void MI_CpuFill8(void *destination, s32 fillValue, s32 byteCount);
extern s32 UiWindow_CreateTextRequest(AlternatingTextRequestParametersView *requestParameters);
extern void UiObj_SetRect(AlternatingTextRequestHostView *object, s32 xPosition, s32 yPosition, s32 width, s32 height);
extern void UiObj_ShowTree(AlternatingTextRequestHostView *object);
extern void UiObj_Destroy(s32 objectAddress);
extern s32 Stub_ReturnZero(AlternatingTextRequestHostView *o, s32 a);

s32 UiWindow_HandleAlternatingTextRequestHostMessage(AlternatingTextRequestHostView *host, s32 *message)
{
    AlternatingTextRequestParametersView requestParameters;

    switch (*message) {
    case 1:
        gUiWindows.alternatingTextRequestHost = host;
        host->messageId = 0xffff;
        requestParameters.initialMessageId = host->messageId;
        requestParameters.requestHost = host;
        MI_CpuFill8(&requestParameters, 0, 0x24);
        requestParameters.f1c = 1;
        requestParameters.frameStyle = 0;
        requestParameters.titleSelector = 0;
        requestParameters.f1c = 1;
        requestParameters.xPlacementOperand = 0x7fff;
        requestParameters.verticalAnchorMode = 0;
        requestParameters.transitionMode = 0;
        requestParameters.sizeMode = 0;
        requestParameters.widthOperandPixels = 0xfc;
        requestParameters.heightPixels = 0x18;
        requestParameters.creationControl.x.c = 1;
        requestParameters.creationControl.x.a = 0;
        requestParameters.creationControl.raw |= 3;
        requestParameters.yPlacementOperand = 0xc;
        host->firstTextRequestAddress = UiWindow_CreateTextRequest(&requestParameters);
        host->secondTextRequestAddress = UiWindow_CreateTextRequest(&requestParameters);
        host->activeRequestIndex = 0xff;
        UiObj_SetRect(host, 0, 0, 0x100, 0xc0);
        UiObj_ShowTree(host);
        break;
    case 2:
        UiObj_Destroy(host->firstTextRequestAddress);
        host->firstTextRequestAddress = 0;
        UiObj_Destroy(host->secondTextRequestAddress);
        host->secondTextRequestAddress = 0;
        host->activeRequestIndex = 0xff;
        gUiWindows.alternatingTextRequestHost = 0;
        break;
    default:
        return Stub_ReturnZero(host, 0);
    }
    return 0;
}
