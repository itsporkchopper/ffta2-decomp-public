#include "types.h"
#pragma opt_strength_reduction off

typedef struct {
    u8 p0[0x78];
    u32 objectFlags;
    u8 p1[0x27];
    u8 requestLifecycleState;
    s32 fa4;
    u32 requestFlags;
    u8 framedWindowParameters[0x24];
    u8 queuedMessageIdCount;
    u8 pd1;
    u16 queuedMessageIds[1];
    u8 pd4[0x20];
    s32 framedWindowId;
} UiTextRequestWindowView;

typedef struct {
    u8 textLineCount;
    u8 pad[3];
    u32 primaryTextLines[0x100];
    u8 rest[0x10c];
} UiTextRequestLineListBuffer;

extern void MI_CpuFill8(void *destination, s32 fillValue, s32 byteCount);
extern void Msg_GetString(u16 messageId, u32 *textAddressOut, void *out2);
extern s32 Obj_CreateAutoSizedTextWindow(void *windowParameters, void *textLines);
extern void Obj_RequestOpenById(s32 objectId);
extern void UiObj_ShowTree(void *treeCursor);

void UiWindow_StartTextRequest(UiTextRequestWindowView *requestWindow)
{
    UiTextRequestLineListBuffer textLines;
    s32 i;
    s32 windowId;
    MI_CpuFill8(&textLines, 0, 0x510);
    textLines.textLineCount = requestWindow->queuedMessageIdCount;
    i = 0;
    goto cond;
body:
    Msg_GetString(requestWindow->queuedMessageIds[i], &textLines.primaryTextLines[i], textLines.rest);
    i++;
cond:
    if (i < requestWindow->queuedMessageIdCount) {
        goto body;
    }
    windowId = Obj_CreateAutoSizedTextWindow(requestWindow->framedWindowParameters, &textLines);
    requestWindow->framedWindowId = windowId;
    Obj_RequestOpenById(windowId);
    requestWindow->requestLifecycleState = 1;
    requestWindow->fa4 = 0;
    requestWindow->requestFlags &= ~0x40;
    if (requestWindow != 0) {
        requestWindow->objectFlags &= ~0x80;
    }
    UiObj_ShowTree(requestWindow);
}
