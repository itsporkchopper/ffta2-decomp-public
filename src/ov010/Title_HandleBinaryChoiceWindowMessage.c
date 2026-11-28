#include "types.h"

typedef struct {
    u8 pad0[0x18];
    u32 layoutResource;
    u8 pad1c[0xf0 - 0x1c];
    u32 binaryChoiceIndex;
    u8 padf4[0x108 - 0xf4];
    u32 w108;
} TitleWindowContextAccess;

typedef struct {
    u32 pad[2];
    u32 w8;
    s16 x;
    s16 y;
    u16 width;
    u16 height;
} TitleElementRectAccess;

typedef struct {
    u8 pad[4];
    s16 x;
    s16 y;
    u16 width;
    u16 height;
} TitleLayoutRectAccess;

typedef struct {
    u8 pad0[0x1c];
    s16 x;
    s16 y;
    u8 pad20[4];
    u8 sub[0x7c - 0x24];
    u8 w7c[1];
} TitleChoiceWindowAccess;

extern TitleWindowContextAccess *gTitle;
extern u16 gTitleMenuChoiceElementIds[];
extern TitleLayoutRectAccess *UiElements_BuildFromLayout(void *a, u32 b, u32 c, void *d);
extern void UiObj_SetRect(void *a, s32 b, s32 c, u32 d, u32 e);
extern void UiObj_ShowTree(void *a);
extern TitleElementRectAccess *UiElement_FindById(void *a, u32 b);
extern void UiElement_SetOpacityWeightWithChildren(void *a, u32 b);
extern void UiElement_UpdateImagePolygonIds(void *a);
extern void UiElement_SetAssociatedImagesUseUiPolygonIds(void *a, u32 b);
extern void UiElement_SetVisibleWithChildren(void *a, u32 b);
extern void HitRects_Init(void *a);
extern void HitRects_Add(void *a, void *b, u32 c);
extern u32 Stub_ReturnZero(void *a, u32 b);

u32 Title_HandleBinaryChoiceWindowMessage(TitleChoiceWindowAccess *window, u32 *message)
{
    switch (*message) {
    case 1: {
        TitleLayoutRectAccess *layoutRect;
        u16 ids[2];
        s32 rect[4];
        s32 i;
        u32 layoutResource = gTitle->layoutResource;
        if (window == 0) {
            layoutRect = 0;
        } else {
            layoutRect = UiElements_BuildFromLayout(window->sub, layoutResource, 3, window);
        }
        ids[0] = gTitleMenuChoiceElementIds[5];
        ids[1] = gTitleMenuChoiceElementIds[6];
        UiObj_SetRect(window, layoutRect->x, layoutRect->y, layoutRect->width, layoutRect->height);
        HitRects_Init(window->w7c);
        i = 0;
        goto cond;
    body: {
            TitleElementRectAccess *element = UiElement_FindById(window->sub, ids[i]);
            UiElement_SetAssociatedImagesUseUiPolygonIds(element, 1);
            rect[0] = window->x + element->x;
            rect[1] = window->y + element->y;
            rect[2] = element->width + (window->x + element->x);
            rect[3] = element->height + (window->y + element->y);
            HitRects_Add(window->w7c, rect, 1);
        }
        i++;
    cond:
        if (i < 2) goto body;
        UiObj_ShowTree(window);
        break;
    }
    case 8: {
        TitleElementRectAccess *element;
        element = UiElement_FindById(window->sub, 1);
        if (gTitle->binaryChoiceIndex == 0) {
            UiElement_SetVisibleWithChildren(element, 0);
        } else {
            UiElement_SetVisibleWithChildren(element, 1);
        }
        element = UiElement_FindById(window->sub, 3);
        if (gTitle->binaryChoiceIndex == 0) {
            UiElement_SetVisibleWithChildren(element, 1);
        } else {
            UiElement_SetVisibleWithChildren(element, 0);
        }
        element = UiElement_FindById(window->sub, 8);
        if (gTitle->binaryChoiceIndex == 1) {
            UiElement_SetVisibleWithChildren(element, 0);
        } else {
            UiElement_SetVisibleWithChildren(element, 1);
        }
        element = UiElement_FindById(window->sub, 10);
        if (gTitle->binaryChoiceIndex == 1) {
            UiElement_SetVisibleWithChildren(element, 1);
        } else {
            UiElement_SetVisibleWithChildren(element, 0);
        }
        element = UiElement_FindById(window->sub, 0);
        UiElement_SetOpacityWeightWithChildren(element, gTitle->w108 & 0xff);
        UiElement_UpdateImagePolygonIds(element);
        element = UiElement_FindById(window->sub, 7);
        UiElement_SetOpacityWeightWithChildren(element, gTitle->w108 & 0xff);
        UiElement_UpdateImagePolygonIds(element);
        break;
    }
    default:
        return Stub_ReturnZero(window, 0);
    }
    return 0;
}
