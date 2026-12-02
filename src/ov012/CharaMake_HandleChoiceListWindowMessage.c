#include "pad.h"
#include "chara_make.h"

extern UiLayoutHeader *UiElements_BuildFromLayout(void *, u32, u32, void *);
extern UiElement *UiElement_FindById(void *, u32);
extern void UiList_SetItemDrawCallback(UiList *, UiListDrawCallback);
extern void UiObj_SetHitTestEnabled(UiList *, s32);
extern void UiObj_SetRect(void *, s32, s32, s32, s32);
extern void UiList_InitHitRects(UiList *, void *, s32, s32);



extern s32 Touch_GetFlags(void);
extern void UiList_HandleInput(UiList *, s32, s32, s32, s32);
extern void HitRects_Register(void *);
extern void HitRects_Unregister(void *);
extern s32 Stub_ReturnZero(void *, s32);

s32 CharaMake_HandleChoiceListWindowMessage(CharaMakeChoiceListWindow *self, u32 *msg) {
    switch (msg[0]) {
    case 1: {
        CharaMakeWindowConfig *windowConfig = (CharaMakeWindowConfig *)msg[2];
        u32 resourceArg = msg[1];
        u32 layoutSelector;
        UiLayoutHeader *layoutHeader;
        UiElement *listElement;
        self->state = windowConfig->state;
        layoutSelector = windowConfig->layoutSelector;
        layoutHeader = self ? UiElements_BuildFromLayout(&self->object.elementStorage, resourceArg, layoutSelector, self) : 0;
        listElement = UiElement_FindById(&self->object.elementStorage, windowConfig->listElementId);
        self->list = ((UiChildListElement *)listElement)->childList;
        if (windowConfig->itemDrawCallback != 0) UiList_SetItemDrawCallback(self->list, windowConfig->itemDrawCallback);
        UiObj_SetHitTestEnabled(self->list, 0);
        if (self->list != 0) self->list->cancelSoundId = -1;
        if (self->list != 0) self->list->confirmNonzeroResultSoundId = -1;
        UiObj_SetRect(self, layoutHeader->originX, layoutHeader->originY, layoutHeader->width, layoutHeader->height);
        UiList_InitHitRects(self->list, self->hitRects, 0, 0);
        break;
    }
    case 12: {
        UiList *list = self->list;
        s32 padPressed = Pad_GetPressed();
        s32 padRepeat = Pad_GetRepeat();
        s32 padHeld = Pad_GetHeld();
        UiList_HandleInput(list, padPressed, padRepeat, padHeld, Touch_GetFlags());
        break;
    }
    case 5:
        HitRects_Register(self->hitRects);
        break;
    case 4:
        HitRects_Unregister(self->hitRects);
        break;
    case 8: {
        UiList *list = self->list;
        s32 currentListFlag;
        s32 choiceInputEnabled;
        if (list != 0) currentListFlag = list->hitTestEnabled != 0;
        else currentListFlag = 0;
        choiceInputEnabled = self->state->choiceInputEnabled;
        if (choiceInputEnabled != currentListFlag) UiObj_SetHitTestEnabled(list, choiceInputEnabled);
        break;
    }
    case 13:
        switch (msg[1]) {
        case 0x8000:
            break;
        case 0x8001: {
            CharaMakeState *state = self->state;
            state->selectedChoices[state->choiceStep] = msg[2];
            UiObj_SetHitTestEnabled(self->list, 0);
            self->state->choiceInputEnabled = 0;
            self->state->choiceConfirmed = 1;
            break;
        }
        case 0x8002:
            break;
        }
        break;
    default:
        return Stub_ReturnZero(self, 0);
    }
    return 0;
}
