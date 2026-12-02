#include "ui_object.h"


typedef struct UiTextPanelObject {
    UiObj base;
    u32 panelId;
    u8 state;
    u8 verticalSlotIndex;
    u16 messageId;
    u16 layoutId;
    s8 horizontalGroupIndex;
    u8 paletteIndex;
    u32 feedbackState : 8;
    u32 feedbackFrames : 8;
    s32 touchEnabled : 1;
    s32 inactive : 1;
    s32 f88_18 : 1;
    s32 f88_19 : 1;
    s32 f88_20 : 1;
    s32 paletteFlashEnabled : 1;
} UiTextPanelObject;

typedef struct UiTextPanelMessage {
    s32 messageId;
    s32 horizontalGroupIndex;
    s32 layoutId;
} UiTextPanelMessage;

extern void *gUiWindowSharedHelpLayoutResource;
extern const u8 gUiTextPanelNonzeroSelectorTransitionPreset[];
extern const u8 gUiTextPanelZeroSelectorTransitionPreset[];

extern UiLayoutHeader *UiElements_BuildFromLayout(void *storageArg, void *resourceArg, s32 n, UiTextPanelObject *parentObject);
extern void *UiElement_FindById(void *elementStorage, s32 n);
extern void UiImage_SetPaletteIndex(void *imageElement, s32 paletteIndex);
extern void UiObj_ConfigureTransitions(UiTextPanelObject *object, const void *descriptors);
extern void UiObj_SetRect(UiTextPanelObject *object, s32 x, s32 y, s32 width, s32 height);
extern void UiObj_SetDrawPriority(UiTextPanelObject *object, s32 drawPriority);
extern s32 Stub_ReturnZero(UiTextPanelObject *o, s32 a);
extern void UiTextPanel_ClearText(UiTextPanelObject *panel);
extern void UiTextPanel_GetBounds(UiTextPanelObject *panel, void *buf);
extern void HitRects_Init(void *hitRects);
extern void HitRects_Add(void *p, void *q, s32 n);
extern void HitRects_Register(void *p);
extern void HitRects_Unregister(void *p);

s32 UiTextPanel_HandleMessage(UiTextPanelObject *self, UiTextPanelMessage *msg)
{
    UiLayoutHeader *layout;
    void *element;
    u32 bounds[4];
    void *layoutResource;
    s32 layoutId;

    switch (msg->messageId) {
    case 1:
        layoutId = msg->layoutId;
        layoutResource = gUiWindowSharedHelpLayoutResource;
        if (self == 0) {
            layout = 0;
        } else {
            layout = UiElements_BuildFromLayout(&self->base.elementStorage, layoutResource, layoutId, self);
        }
        self->panelId = 0;
        self->state = 0;
        self->verticalSlotIndex = 0;
        self->messageId = 0;
        self->horizontalGroupIndex = msg->horizontalGroupIndex;
        self->layoutId = msg->layoutId;
        *(u32 *)((u8 *)self + 0x88) = 0;
        self->feedbackState = 0;
        self->paletteFlashEnabled = 1;
        if (self->layoutId == 0xb) self->f88_19 = 1;
        self->inactive = 1;
        UiTextPanel_ClearText(self);
        UiObj_SetDrawPriority(self, 0x5a);
        UiObj_SetRect(self, layout->originX, layout->originY, layout->width, layout->height);
        break;
    case 3:
        if (self->horizontalGroupIndex != 0) {
            UiObj_ConfigureTransitions(self, gUiTextPanelNonzeroSelectorTransitionPreset);
        } else {
            UiObj_ConfigureTransitions(self, gUiTextPanelZeroSelectorTransitionPreset);
        }
        if (self->panelId & 0x80) UiObj_ConfigureTransitions(self, 0);
        self->state = 1;
        break;
    case 5:
        UiTextPanel_GetBounds(self, bounds);
        HitRects_Init((u8 *)self + 0x8c);
        HitRects_Add((u8 *)self + 0x8c, bounds, 1);
        HitRects_Register((u8 *)self + 0x8c);
        self->touchEnabled = 1;
        self->state = 2;
        break;
    case 8:
        if (self->paletteFlashEnabled == 0) break;
        switch (self->feedbackState) {
        case 1:
            element = UiElement_FindById(&self->base.elementStorage, 0);
            UiImage_SetPaletteIndex(element, 3);
            element = UiElement_FindById(&self->base.elementStorage, 1);
            UiImage_SetPaletteIndex(element, 3);
            self->feedbackState = 2;
            self->feedbackFrames = 0;
            break;
        case 2:
            self->feedbackFrames = self->feedbackFrames + 1;
            if (self->feedbackFrames >= 4) {
                element = UiElement_FindById(&self->base.elementStorage, 0);
                UiImage_SetPaletteIndex(element, self->paletteIndex);
                element = UiElement_FindById(&self->base.elementStorage, 1);
                UiImage_SetPaletteIndex(element, self->paletteIndex);
                self->feedbackState = 0;
                self->feedbackFrames = 0;
            }
            break;
        }
        break;
    case 4:
        HitRects_Unregister((u8 *)self + 0x8c);
        self->state = 3;
        break;
    case 6:
        UiTextPanel_ClearText(self);
        self->inactive = 1;
        self->f88_18 = 0;
        break;
    default:
        return Stub_ReturnZero(self, 0);
    }
    return 0;
}
