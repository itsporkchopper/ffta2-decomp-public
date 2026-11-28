#include "types.h"

typedef struct {
    u8 pad0[0x18];
    u32 layoutResource;
    u8 pad1c[0xf4 - 0x1c];
    u32 languageChoiceIndex;
    u8 padf8[0x108 - 0xf8];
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
#define BR(id) w = UiElement_FindById(o->sub, id); UiElement_SetOpacityWeightWithChildren(w, gTitle->w108 & 0xff); UiElement_UpdateImagePolygonIds(w)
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

u32 Title_HandleLanguageChoiceWindowMessage(TitleChoiceWindowAccess *o, u32 *message)
{
    switch (*message) {
    case 1: {
        TitleLayoutRectAccess *layoutRect;
        u16 ids[3];
        s32 rect[4];
        s32 i;
        u32 layoutResource = gTitle->layoutResource;
        if (o == 0) {
            layoutRect = 0;
        } else {
            layoutRect = UiElements_BuildFromLayout(o->sub, layoutResource, 4, o);
        }
        ids[0] = gTitleMenuChoiceElementIds[7];
        ids[1] = gTitleMenuChoiceElementIds[8];
        ids[2] = gTitleMenuChoiceElementIds[9];
        SET(0xe, 0);
        SET(0x10, 0);
        UiObj_SetRect(o, layoutRect->x, layoutRect->y, layoutRect->width, layoutRect->height);
        HitRects_Init(o->w7c);
        i = 0;
        goto cond1;
    body1: {
            TitleElementRectAccess *element = UiElement_FindById(o->sub, ids[i]);
            UiElement_SetAssociatedImagesUseUiPolygonIds(element, 1);
            rect[0] = o->x + element->x;
            rect[1] = o->y + element->y;
            rect[2] = element->width + (o->x + element->x);
            rect[3] = element->height + (o->y + element->y);
            HitRects_Add(o->w7c, rect, 1);
        }
        i++;
    cond1:
        if (i < 3) goto body1;
        UiObj_ShowTree(o);
        break;
    }
    case 8: {
        TitleElementRectAccess *w;
        if (gTitle->languageChoiceIndex == 0) {
            SET(1, 0);
            SET(3, 1);
        } else {
            SET(1, 1);
            SET(3, 0);
        }
        if (gTitle->languageChoiceIndex == 1) {
            SET(0x1b, 0);
            SET(0x1d, 1);
        } else {
            SET(0x1b, 1);
            SET(0x1d, 0);
        }
        if (gTitle->languageChoiceIndex == 2) {
            SET(0x28, 0);
            SET(0x2a, 1);
        } else {
            SET(0x28, 1);
            SET(0x2a, 0);
        }
        BR(0);
        BR(0xd);
        BR(0x1a);
        BR(0x27);
        break;
    }
    default:
        return Stub_ReturnZero(o, 0);
    }
    return 0;
}
