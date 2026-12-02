#include "types.h"

typedef struct {
    u32 sizeMode;
    u32 verticalAnchorMode;
    u32 transitionMode;
    u32 frameStyle;
    s16 xPlacementOperand;
    s16 yPlacementOperand;
    u32 w14;
    u32 titleSelector;
    u32 revealDelayMode;
    u32 f0 : 1;
    u32 f1 : 1;
    u32 f2 : 1;
    u32 textAdvanceInputSuppressed : 1;
    u32 f4 : 1;
    u32 nonChoicePageAdvanceEnabled : 1;
    u32 backgroundQuadEnabled : 1;
} PartyMenuMessageWindowRequest;

extern void MI_CpuFill8(void *, s32, s32);
extern void Msg_CopyRecord(s32, void *);
extern s32 Msg_ContainsChoiceControl(s32);
extern s32 Obj_CreateMessageWindow(void *, void *);
extern void Obj_RequestOpenById(s32);

s32 PartyMenu_CreateMessageWindow(s32 messageId, s32 *hasControl7Out, u32 backgroundQuadEnabled, u32 flags, u32 titleSelector) {
    PartyMenuMessageWindowRequest request;
    u32 messageRecord[4];
    s32 windowId;
    MI_CpuFill8(messageRecord, 0, 0x10);
    Msg_CopyRecord(messageId, messageRecord);
    if (hasControl7Out != 0) {
        *hasControl7Out = Msg_ContainsChoiceControl(messageId) != 0;
    }
    MI_CpuFill8(&request, 0, 0x24);
    request.revealDelayMode = 1;
    request.verticalAnchorMode = 0;
    request.textAdvanceInputSuppressed = 1;
    request.xPlacementOperand = 0x7fff;
    request.sizeMode = 1;
    request.verticalAnchorMode = 0;
    request.transitionMode = 1;
    request.frameStyle = 0;
    request.yPlacementOperand = 0x10;
    request.titleSelector = titleSelector;
    if (flags & 4) {
        request.nonChoicePageAdvanceEnabled = 1;
        request.textAdvanceInputSuppressed = 0;
    }
    if (hasControl7Out != 0) {
        request.f1 = 1;
        request.f0 = 1;
    }
    if (flags & 1) {
        request.f0 = 1;
    }
    if (flags & 2) {
        request.f1 = 1;
    }
    request.backgroundQuadEnabled = backgroundQuadEnabled;
    windowId = Obj_CreateMessageWindow(&request, messageRecord);
    Obj_RequestOpenById(windowId);
    return windowId;
}
