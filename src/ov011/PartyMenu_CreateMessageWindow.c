#include "types.h"

typedef struct {
    u32 w0;
    u32 w4;
    u32 w8;
    u32 wc;
    s16 h10;
    s16 h12;
    u32 w14;
    u32 w18;
    u32 w1c;
    u32 f0 : 1;
    u32 f1 : 1;
    u32 f2 : 1;
    u32 f3 : 1;
    u32 f4 : 1;
    u32 f5 : 1;
    u32 f6 : 1;
} PartyMenuMessageWindowRequest;

extern void MI_CpuFill8(void *, s32, s32);
extern void Msg_CopyRecord(s32, void *);
extern s32 Msg_ContainsChoiceControl(s32);
extern s32 Obj_CreateMessageWindow(void *, void *);
extern void Obj_RequestOpenById(s32);

s32 PartyMenu_CreateMessageWindow(s32 messageId, s32 *hasControl7Out, u32 f, u32 flags, u32 e) {
    PartyMenuMessageWindowRequest request;
    u32 messageRecord[4];
    s32 windowId;
    MI_CpuFill8(messageRecord, 0, 0x10);
    Msg_CopyRecord(messageId, messageRecord);
    if (hasControl7Out != 0) {
        *hasControl7Out = Msg_ContainsChoiceControl(messageId) != 0;
    }
    MI_CpuFill8(&request, 0, 0x24);
    request.w1c = 1;
    request.w4 = 0;
    request.f3 = 1;
    request.h10 = 0x7fff;
    request.w0 = 1;
    request.w4 = 0;
    request.w8 = 1;
    request.wc = 0;
    request.h12 = 0x10;
    request.w18 = e;
    if (flags & 4) {
        request.f5 = 1;
        request.f3 = 0;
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
    request.f6 = f;
    windowId = Obj_CreateMessageWindow(&request, messageRecord);
    Obj_RequestOpenById(windowId);
    return windowId;
}
