#include "types.h"

typedef struct MenuWidgetItemListFlagAccess { s32 f0 : 1; s32 f1 : 1; s32 f2 : 1; s32 f3 : 1; s32 f4 : 1; } MenuWidgetItemListFlagAccess;
typedef struct MenuWidgetLayoutRectAccess { u8 pad[4]; s16 x; s16 y; u16 width; u16 height; } MenuWidgetLayoutRectAccess;
typedef struct MenuWidgetTransitionWords { u16 v[8]; } MenuWidgetTransitionWords;

extern MenuWidgetTransitionWords gMenuWidgetItemIconTextListTransitions;
extern u8 gMenuWidgetItemIconTextListResourceLoadDescriptor[];
extern MenuWidgetLayoutRectAccess *UiElements_BuildFromLayout(u8 *p, u32 a, u32 b, u8 *c);
extern u8 *UiElement_FindById(u8 *p, u32 n);
extern void UiList_SetItemDrawCallback(u32 a, void *b);
extern void UiText_SetMessage(u8 *e, u32 a, u32 b);
extern u32 Mem_AllocFromHeap(u32 a, u32 b, u32 c, u32 d);
extern void Mem_Free(u32 a);
extern void MenuWidget_PopulateItemIconTextList(u8 *p, u32 id);
extern BOOL MenuWidget_DrawItemIconTextListItem(u8 *p, u8 *base, u32 unused, s32 idx);
extern u32 ResourceLoad_Start(u8 *a, u32 b, u8 *c);
extern u32 ResourceLoad_GetItemIconTexture(u32 a);
extern void ResourceLoad_RequestDestroy(u32 a);
extern void UiImage_SetTexture(u8 *e, u32 a);
extern void UiObj_SetRect(u8 *p, s32 a, s32 b, u32 c, u32 d);
extern void UiObj_ConfigureTransitions(u8 *p, MenuWidgetTransitionWords *t);
extern void UiObj_ShowTree(u8 *p);
extern void UiObj_SetDrawPriority(u8 *p, u32 v);
extern void UiObj_Destroy(u8 *p);
extern void UiObj_HideTree(u8 *p);
extern s32 Stub_ReturnZero(u8 *p, u32 v);

s32 MenuWidget_HandleItemIconTextListMessage(u8 *window, u32 *message)
{
    MenuWidgetItemListFlagAccess *flags = (MenuWidgetItemListFlagAccess *)(window + 0x80);
    switch (message[0]) {
    case 1: {
        u16 *initArgs = (u16 *)message[1];
        MenuWidgetLayoutRectAccess *layoutRect;
        u32 rowList;
        u32 layoutResource;
        window[0x7c] = 0xc;
        layoutResource = *(u32 *)(initArgs + 2);
        if (window == 0) {
            layoutRect = 0;
        } else {
            layoutRect = UiElements_BuildFromLayout(window + 0x24, layoutResource, 4, window);
        }
        rowList = *(u32 *)(UiElement_FindById(window + 0x24, 8) + 0x14);
        *(u32 *)(window + 0xac) = rowList;
        UiList_SetItemDrawCallback(rowList, MenuWidget_DrawItemIconTextListItem);
        UiText_SetMessage(UiElement_FindById(window + 0x24, 9), 0x42a5, 0);
        *(u32 *)(window + 0xa8) = Mem_AllocFromHeap(5, 0x300, 5, *(u32 *)(window + 0x80) = 0);
        MenuWidget_PopulateItemIconTextList(window, initArgs[0]);
        *(u32 *)(window + 0xb0) = ResourceLoad_Start(gMenuWidgetItemIconTextListResourceLoadDescriptor, 1, window);
        UiObj_SetRect(window, layoutRect->x, layoutRect->y, layoutRect->width, layoutRect->height);
        break;
    }
    case 7: {
        u32 loadedResource = ResourceLoad_GetItemIconTexture(*(u32 *)(window + 0xb0));
        u8 *rowListState = *(u8 **)(window + 0xac);
        u32 childWindow;
        MenuWidgetTransitionWords transitionWords;
        if (rowListState != 0) {
            childWindow = *(u32 *)(rowListState + 0x7c);
        } else {
            childWindow = 0;
        }
        UiImage_SetTexture(UiElement_FindById((u8 *)(childWindow + 0x24), 3), loadedResource);
        transitionWords = gMenuWidgetItemIconTextListTransitions;
        UiObj_ConfigureTransitions(window, &transitionWords);
        UiObj_ShowTree(window);
        UiObj_SetDrawPriority(window, 0x63);
        if (window != 0) {
            *(u32 *)(window + 0x70) = 0x4e20;
        }
        break;
    }
    case 5:
        flags->f0 = 1;
        break;
    case 8:
        if (flags->f1) {
            UiObj_HideTree(window);
            flags->f1 = 0;
        }
        break;
    case 6:
        flags->f3 = 1;
        if (flags->f4) {
            UiObj_Destroy(window);
        }
        break;
    case 2:
        if (*(u32 *)(window + 0xa8) != 0) {
            if (*(u32 *)(window + 0xa8) != 0) {
                Mem_Free(*(u32 *)(window + 0xa8));
            }
            *(u32 *)(window + 0xa8) = 0;
        }
        if (*(u32 *)(window + 0xb0) != 0) {
            ResourceLoad_RequestDestroy(*(u32 *)(window + 0xb0));
            *(u32 *)(window + 0xb0) = 0;
        }
        break;
    default:
        return Stub_ReturnZero(window, 0);
    }
    return 0;
}
