#include "resource_load_descriptor.h"
#include "ui_object.h"
#include "pad.h"
#include "ui_list.h"

typedef struct UiUnitSummaryMessage { s32 id; s32 itemVisibilityMode; s32 unit; } UiUnitSummaryMessage;
typedef struct UiUnitSummaryTransitionPresetView { u16 transitionHalfwords[8]; } UiUnitSummaryTransitionPresetView;
typedef struct UiUnitSummaryHitRectangle { s32 left, top, right, bottom; } UiUnitSummaryHitRectangle;
typedef struct UiUnitSummaryWindowView {
    UiObj base;
    s32 f7c;
    s32 unit;
    u8 lifecyclePhase;
    u8 stockItemIndex;
    u8 pad86[2];
    UiList *summaryList;
    s32 resourceLoadRequest;
    u8 hitRectsStoragePrefix[1];
} UiUnitSummaryWindowView;

extern s32 gUiWindows[];
extern const ResourceLoadDescriptor gUiWindowUnitSummaryLoadDescriptors[5];
extern const char gUiWindowUnitSummaryLayoutKeyStorage[];
extern const UiUnitSummaryTransitionPresetView gUiWindowUnitSummaryTransitionPreset;

extern s32 ResourceLoad_GetFilePayloadByKey(s32 group, const char *k);
extern UiLayoutHeader *UiElements_BuildFromLayout(void *storageArg, s32 resourceArg, s32 layoutId, void *parentObject);
extern u8 *UiElement_FindById(void *elementStorage, s32 n);
extern void UiList_SetItemDrawCallback(void *list, void *drawCallback);
extern void UiWindow_DrawUnitSummaryRow(void);
extern void UiWindow_UpdateUnitSummary(UiUnitSummaryWindowView *self);
extern void UiObj_SetRect(UiUnitSummaryWindowView *object, s32 x, s32 y, s32 width, s32 height);
extern void UiObj_ConfigureTransitions(UiUnitSummaryWindowView *object, void *descriptors);
extern void UiObj_ShowTree(UiUnitSummaryWindowView *treeCursor);
extern void UiTextPanel_SetGroupOffset(s32 i, s32 b, s32 c);
extern void UiTextPanel_Show(s32 groupSelector, s32 panelId, s32 messageId, s32 verticalSlotIndex);
extern void Sound_PlayMenuEffect(s32 n);
extern void HitRects_Init(void *hitRects);
extern void HitRects_Add(void *p, void *r, s32 n);
extern void HitRects_Register(void *p);

extern u32 Touch_GetFlags(void);
extern s32 Touch_GetPos(u8 *touchXOut, u8 *touchYOut);
extern s32 HitRects_FindAt(void *hitRects, s32 x, s32 y, s32 c);
extern s32 UiTextPanel_GetTouchStateById(s32 n);
extern void UiObj_RequestDestroy(UiUnitSummaryWindowView *object);
extern void UiElements_ClearTextUploadMarks(void *elementStorage);
extern void UiWindow_RefreshUnitSummaryImageAttributes(UiUnitSummaryWindowView *self);
extern void HitRects_Unregister(void *p);
extern void UiTextPanel_HideGroup(s32 n);
extern void ResourceLoad_RequestDestroy(s32 group);
extern s32 Stub_ReturnZero(UiUnitSummaryWindowView *o, s32 n);

s32 UiWindow_HandleUnitSummaryMessage(UiUnitSummaryWindowView *self, UiUnitSummaryMessage *message)
{
    UiUnitSummaryTransitionPresetView transitionPreset;
    UiUnitSummaryHitRectangle windowHitRectangle;
    u8 touchCoordinates[2];
    UiLayoutHeader *layoutHeader;
    s32 layoutDataAddress;
    u32 inputButtons, touchFlags;
    u8 previousStockItemIndex;

    switch (message->id) {
    case 1:
        gUiWindows[2] = (s32)self;
        self->f7c = message->itemVisibilityMode;
        self->unit = message->unit;
        self->lifecyclePhase = 1;
        self->stockItemIndex = 0;
        self->resourceLoadRequest = (s32)ResourceLoad_Start((u32)gUiWindowUnitSummaryLoadDescriptors, 5, (u32)self);
        break;
    case 7:
        layoutDataAddress = ResourceLoad_GetFilePayloadByKey(self->resourceLoadRequest, gUiWindowUnitSummaryLayoutKeyStorage);
        if (self == 0) layoutHeader = 0;
        else layoutHeader = UiElements_BuildFromLayout(&((UiObj *)self)->elementStorage, layoutDataAddress, 0xa, self);
        self->summaryList = ((UiChildListElement *)UiElement_FindById(&((UiObj *)self)->elementStorage, 0x16))->childList;
        UiList_SetItemDrawCallback(self->summaryList, UiWindow_DrawUnitSummaryRow);
        UiWindow_UpdateUnitSummary(self);
        UiObj_SetRect(self, layoutHeader->originX, layoutHeader->originY, layoutHeader->width, layoutHeader->height);
        transitionPreset = gUiWindowUnitSummaryTransitionPreset;
        UiObj_ConfigureTransitions(self, &transitionPreset);
        UiObj_ShowTree(self);
        UiTextPanel_SetGroupOffset(0, 0, 0);
        UiTextPanel_SetGroupOffset(2, 0, 0);
        UiTextPanel_Show(0, 3, 0x23de, 0);
        break;
    case 3:
        Sound_PlayMenuEffect(0x16);
        self->lifecyclePhase = 3;
        break;
    case 5:
        windowHitRectangle.left = self->base.x;
        windowHitRectangle.top = self->base.y;
        windowHitRectangle.right = windowHitRectangle.left + self->base.widthBits;
        windowHitRectangle.bottom = windowHitRectangle.top + self->base.heightBits;
        HitRects_Init(self->hitRectsStoragePrefix);
        HitRects_Add(self->hitRectsStoragePrefix, &windowHitRectangle, 1);
        HitRects_Register(self->hitRectsStoragePrefix);
        self->lifecyclePhase = 4;
        break;
    case 12:
        if (self->lifecyclePhase != 4) break;
        previousStockItemIndex = self->stockItemIndex;
        inputButtons = Pad_GetPressed();
        touchFlags = Touch_GetFlags();
        if (touchFlags != 0) {
            if (Touch_GetPos(&touchCoordinates[1], &touchCoordinates[0]) != 0) {
                if (touchFlags & 4) {
                    if (HitRects_FindAt(self->hitRectsStoragePrefix, touchCoordinates[1], touchCoordinates[0], 1) >= 0) inputButtons = 0x10;
                } else if (touchFlags & 2) {
                    if (UiTextPanel_GetTouchStateById(3) == 3) inputButtons = 2;
                }
            }
        }
        if (inputButtons & 2) {
            UiObj_RequestDestroy(self);
        } else if (inputButtons & 0x20) {
            if (self->stockItemIndex == 0) self->stockItemIndex = 3;
            else self->stockItemIndex--;
        } else if (inputButtons & 0x10) {
            if (self->stockItemIndex == 3) self->stockItemIndex = 0;
            else self->stockItemIndex++;
        }
        if (self->stockItemIndex != previousStockItemIndex) {
            s32 rowWindowAddress;
            if (self->summaryList != 0 && (rowWindowAddress = (s32)self->summaryList->renderObject) != 0) UiElements_ClearTextUploadMarks(&((UiObj *)rowWindowAddress)->elementStorage);
            Sound_PlayMenuEffect(8);
        }
        break;
    case 10:
        UiWindow_RefreshUnitSummaryImageAttributes(self);
        break;
    case 4:
        HitRects_Unregister(self->hitRectsStoragePrefix);
        UiTextPanel_HideGroup(0);
        Sound_PlayMenuEffect(3);
        self->lifecyclePhase = 5;
        if (self != 0) self->base.flagsWord |= 0x80;
        break;
    case 2:
        if (self->resourceLoadRequest != 0) {
            ResourceLoad_RequestDestroy(self->resourceLoadRequest);
            self->resourceLoadRequest = 0;
        }
        gUiWindows[2] = 0;
        break;
    default:
        return Stub_ReturnZero(self, 0);
    }
    return 0;
}
