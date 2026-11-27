#include "types.h"

typedef struct {
    u8 pad0[0x18];
    u32 layoutResource;
    u8 pad1c[0x108 - 0x1c];
    u32 w108;
} TitleWindowContextAccess;

typedef struct {
    u32 pad[2];
    u32 w8;
} TitleElementRectAccess;

typedef struct {
    u8 pad[4];
    s16 x;
    s16 y;
    u16 width;
    u16 height;
} TitleLayoutRectAccess;

extern TitleWindowContextAccess *gTitle;
extern TitleLayoutRectAccess *UiElements_BuildFromLayout(void *a, u32 b, u32 c, void *d);
extern void UiObj_SetRect(void *a, s32 b, s32 c, u32 d, u32 e);
extern void UiObj_ShowTree(void *a);
extern TitleElementRectAccess *UiElement_FindById(void *a, u32 b);
extern void UiImage_SetOpacityWeight(void *a, u32 b);
extern void UiImage_UpdatePolygonId(void *a);
extern u32 Stub_ReturnZero(void *a, u32 b);

u32 Title_HandleImageControlWindowMessage(u8 *window, u32 *message)
{
    switch (*message) {
    case 1: {
        TitleLayoutRectAccess *layoutRect;
        u32 layoutResource = gTitle->layoutResource;
        if (window == 0) {
            layoutRect = 0;
        } else {
            layoutRect = UiElements_BuildFromLayout(window + 0x24, layoutResource, 2, window);
        }
        UiObj_SetRect(window, layoutRect->x, layoutRect->y, layoutRect->width, layoutRect->height);
        UiObj_ShowTree(window);
        break;
    }
    case 8: {
        TitleElementRectAccess *element = UiElement_FindById(window + 0x24, 0);
        UiImage_SetOpacityWeight(element, gTitle->w108 & 0xff);
        UiImage_UpdatePolygonId(element);
        element->w8 |= 0x400000;
        break;
    }
    default:
        return Stub_ReturnZero(window, 0);
    }
    return 0;
}
