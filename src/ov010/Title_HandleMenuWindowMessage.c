#include "types.h"

typedef struct {
    u8 pad0[0x18];
    u32 layoutResource;
    u8 pad1c[0xec - 0x1c];
    u32 menuSelectionIndex;
    u32 wf0;
    u32 wf4;
    u32 wf8;
    u32 wfc;
    u32 w100;
    u32 w104;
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
#define SET(id, v) UiElement_SetVisibleWithChildren(UiElement_FindById(o->sub, id), v)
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

#pragma opt_lifetimes off
u32 Title_HandleMenuWindowMessage(TitleChoiceWindowAccess *o, u32 *message)
{
    s32 i;
    TitleElementRectAccess *element;
    switch (*message) {
    case 1: {
        TitleLayoutRectAccess *layoutRect;
        s32 rect[4];
        u32 layoutResource = gTitle->layoutResource;
        if (o == 0) {
            layoutRect = 0;
        } else {
            layoutRect = UiElements_BuildFromLayout(o->sub, layoutResource, 1, o);
        }
        UiObj_SetRect(o, layoutRect->x, layoutRect->y, layoutRect->width, layoutRect->height);
        HitRects_Init(o->w7c);
        i = 0;
        goto cond1;
    body1: {
            TitleElementRectAccess *element = UiElement_FindById(o->sub, gTitleMenuChoiceElementIds[i]);
            UiElement_SetAssociatedImagesUseUiPolygonIds(element, 1);
            rect[0] = o->x + element->x;
            rect[1] = o->y + element->y;
            rect[2] = element->width + (o->x + element->x);
            rect[3] = element->height + (o->y + element->y);
            HitRects_Add(o->w7c, rect, 1);
        }
        i++;
    cond1:
        if (i < 5) goto body1;
        UiObj_ShowTree(o);
        break;
    }
    case 8: {
        if (gTitle->menuSelectionIndex == 0) {
            SET(1, 0);
            SET(3, 1);
            SET(5, 0);
            SET(0x25, 0);
        } else {
            SET(1, 1);
            SET(3, 0);
            SET(5, 0);
            SET(0x25, 0);
        }
        if (gTitle->menuSelectionIndex == 1) {
            SET(0xb, 0);
            SET(0x11, 0);
            if (gTitle->wfc == 1) {
                SET(0xd, 1);
                SET(0x29, 0);
            } else {
                SET(0xd, 0);
                SET(0x29, 1);
            }
        } else {
            if (gTitle->wfc == 1) {
                SET(0xb, 1);
                SET(0x11, 0);
            } else {
                SET(0xb, 0);
                SET(0x11, 1);
            }
            SET(0xd, 0);
            SET(0x29, 0);
        }
        if (gTitle->menuSelectionIndex == 2) {
            SET(0x14, 0);
            SET(0x1a, 0);
            if (gTitle->wf8 == 1) {
                SET(0x16, 1);
                SET(0x2d, 0);
            } else {
                SET(0x16, 0);
                SET(0x2d, 1);
            }
        } else {
            if (gTitle->wf8 == 1) {
                SET(0x14, 1);
                SET(0x1a, 0);
            } else {
                SET(0x14, 0);
                SET(0x1a, 1);
            }
            SET(0x16, 0);
            SET(0x2d, 0);
        }
        if (gTitle->menuSelectionIndex == 3) {
            SET(0x1d, 0);
            SET(0x23, 0);
            if (gTitle->w100 == 1) {
                SET(0x1f, 1);
                SET(0x31, 0);
            } else {
                SET(0x1f, 0);
                SET(0x31, 1);
            }
        } else {
            if (gTitle->w100 == 1) {
                SET(0x1d, 1);
                SET(0x23, 0);
            } else {
                SET(0x1d, 0);
                SET(0x23, 1);
            }
            SET(0x1f, 0);
            SET(0x31, 0);
        }
        if (gTitle->menuSelectionIndex == 4) {
            SET(0x3e, 0);
            SET(0x40, 1);
            SET(0x44, 0);
            SET(0x46, 0);
        } else {
            SET(0x3e, 1);
            SET(0x40, 0);
            SET(0x44, 0);
            SET(0x46, 0);
        }
        i = 0;
        goto cond8;
    body8: {
            element = UiElement_FindById(o->sub, gTitleMenuChoiceElementIds[i]);
            UiElement_SetOpacityWeightWithChildren(element, gTitle->w108 & 0xff);
            UiElement_UpdateImagePolygonIds(element);
        }
        i++;
    cond8:
        if (i < 5) goto body8;
        break;
    }
    default:
        return Stub_ReturnZero(o, 0);
    }
    return 0;
}
