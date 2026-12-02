#include "ui_object.h"
#include "obj_window.h"
#pragma opt_strength_reduction off
#pragma opt_lifetimes off

typedef struct {
    UiObj base;
    u32 callbackHostAddress;
    u8 p1[0x23];
    u8 requestState;
    s32 commandElapsedSteps;
    u32 fa8_0 : 6;
    u32 fa8_6 : 1;
    u32 fa8_r : 25;
    ObjListWindowCreateInfo listWindowParameters;
    u16 choiceCount;
    u8 pfa[6];
    s32 listWindowId;
} UiChoiceRequestStateView;

typedef struct {
    u32 a;
    u16 messageId;
    u16 pad;
    u32 choiceDisabled;
} UiChoiceRowQueryResult;

typedef struct {
    u32 cmd;
    u32 choiceIndex;
    void *choiceRowResult;
} UiChoiceRowQueryMessage;

extern void MI_CpuFill8(void *destination, s32 fillValue, s32 byteCount);
extern void UiObj_CallHandler(u32 object, UiChoiceRowQueryMessage *message);
extern void Msg_GetString(u16 messageId, u32 *textAddressOut, void *out2);
extern s32 Obj_CreateListWindow(ObjListWindowCreateInfo *config, u8 *listData);
extern void Obj_RequestOpenById(s32 objectId);
extern void Obj_DisableChoiceById(s32 objectId, s32 choiceIndex);
extern void UiObj_ShowTree(void *treeCursor);

void UiWindow_StartChoiceRequest(UiChoiceRequestStateView *requestWindow)
{
    ObjListWindowRowData listData;
    UiChoiceRowQueryMessage rowQuery;
    u8 disabledChoiceMask[16];
    UiChoiceRowQueryResult choiceRow;
    s32 i;
    s32 windowId;
    MI_CpuFill8(&listData, 0, 0x510);
    listData.rowCount = requestWindow->choiceCount;
    rowQuery.cmd = 0xe;
    rowQuery.choiceRowResult = &choiceRow.messageId;
    MI_CpuFill8(disabledChoiceMask, 0, 0x10);
    i = 0;
    goto c1;
b1:
    rowQuery.choiceIndex = i;
    MI_CpuFill8(&choiceRow.messageId, 0, 8);
    UiObj_CallHandler(requestWindow->callbackHostAddress, &rowQuery);
    Msg_GetString(choiceRow.messageId, &listData.primaryTexts[i], &choiceRow);
    if (choiceRow.a != 0) {
        listData.unk_404 = choiceRow.a;
    }
    if (choiceRow.choiceDisabled != 0) {
        disabledChoiceMask[i / 8] |= 1 << (i % 8);
    }
    i++;
c1:
    if (i < requestWindow->choiceCount) {
        goto b1;
    }
    windowId = Obj_CreateListWindow(&requestWindow->listWindowParameters, (u8 *)&listData);
    requestWindow->listWindowId = windowId;
    Obj_RequestOpenById(windowId);
    i = 0;
    goto c2;
b2:
    if (disabledChoiceMask[i / 8] & (1 << (i % 8))) {
        Obj_DisableChoiceById(requestWindow->listWindowId, i & 0xff);
    }
    i++;
c2:
    if (i < requestWindow->choiceCount) {
        goto b2;
    }
    requestWindow->requestState = 1;
    requestWindow->commandElapsedSteps = 0;
    requestWindow->fa8_6 = 0;
    if (requestWindow != 0) {
        requestWindow->base.dispatchSuppressed = 0;
    }
    UiObj_ShowTree(requestWindow);
}
