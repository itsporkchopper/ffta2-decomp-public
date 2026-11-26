#include "types.h"

typedef struct MenuWidgetCompositeEvent { u32 type; u32 argument; u32 auxArgument; } MenuWidgetCompositeEvent;
typedef struct MenuWidgetCompositeInitPrefix {
    u8 f0;
    u8 pad1;
    u16 f2;
    s32 f4_0 : 1;
    s32 f4_1 : 1;
    s32 f4_rest : 30;
} MenuWidgetCompositeInitPrefix;

typedef struct MenuWidgetContentUpdateStorage {
    u8 f0, f1, f2, pad3;
    u16 f4, pad6;
    u32 stringTable, fc;
    u32 f10, iconSourceData, secondaryIconSourceData, previewResourceLoadGroup;
} MenuWidgetContentUpdateStorage;

typedef struct MenuWidgetCompositeAccess {
    u8 pad0[0x78];
    u32 f78;
    u8 f7c;
    u8 pad7d[3];
    s32 childrenReady : 1;
    s32 f80_1 : 1;
    s32 f80_2 : 1;
    s32 f80_3 : 1;
    s32 f80_4 : 1;
    u32 f80_rest : 27;
    u8 f84;
    u8 f85;
    u16 f86;
    u8 pageIndex;
    u8 pageCount;
    u8 pad8a[0xd0 - 0x8a];
    u8 fd0;
    u8 deferredAction;
    s16 fd2;
    u16 actionDelayCounter;
    u8 padd6[0xe8 - 0xd6];
    void *contentPanel;
    void *contentLists;
    void *numberRow;
    void *hitRegion;
    void *ff8;
    s32 fc_0 : 1;
    s32 fc_1 : 1;
    s32 fc_2 : 1;
    s32 fc_3 : 1;
    s32 fc_4 : 1;
    s32 fc_5 : 1;
    s32 fc_6 : 1;
    u32 fc_rest : 25;
    void *resourceLoadGroup;
} MenuWidgetCompositeAccess;

extern struct { u8 f0; u8 f1; u8 pad[10]; void *fc; } data_ov007_02142970;

extern void UiObj_SetRect(void *o, s32 a, s32 b, u32 c, u32 d);
extern u32 MenuWidget_ConfigureCompositeMenu(void *o, u32 a, u32 b, u32 c);
extern void UiObj_ShowTree(void *o);
extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern u8 MenuWidget_GetCompositePageView(u32 a, u32 b);
extern void MenuWidget_GetCompositeStringTable(void *o, void *a, void *b);
extern void MenuWidget_CopyContentListsParameters(void *a, void *b);
extern void MenuWidget_RefreshContentLists(void *a);
extern void MenuWidget_SetNumberRowValue(void *a, u32 b);
extern void MenuWidget_UpdateNumberRowImage(void *a, u32 b);
extern void MenuWidget_Dismiss(void *a);
extern void *MenuWidget_CreateContentPanel(u32 a, u32 b);
extern void *MenuWidget_CreateContentLists(u8 a, u8 b, u16 c, u32 d, u32 e, u8 f, u32 g, u32 h, u32 i);
extern void *MenuWidget_CreateNumberRow(u32 a, u32 b);
extern void *MenuWidget_CreateHitRegion(void);
extern u32 MenuWidget_IsReady(void *a);
extern void MenuWidget_CreateCompositeChoiceWindow(void *o, u32 k);
extern void MenuWidget_ProcessCompositeChoiceResult(void *o);
extern void MenuWidget_CloseTree(void *a);
extern void *MenuWidget_PollClosedObject(void *a);
extern void UiObj_HideTree(void *o);
extern void MenuWidget_HandleCompositeMenuInput(void *o);
extern void UiObj_Destroy(void *o);
extern void ResourceLoad_RequestDestroy(void *a);
extern u32 Stub_ReturnZero(void *o, u32 a);

u32 MenuWidget_HandleCompositeMenuMessage(MenuWidgetCompositeAccess *window, MenuWidgetCompositeEvent *message)
{
    switch (message->type) {
    case 1: {
        MenuWidgetCompositeInitPrefix *initArgs = (MenuWidgetCompositeInitPrefix *)message->argument;
        data_ov007_02142970.fc = window;
        window->f7c = 4;
        *(u32 *)((u8 *)window + 0x80) = 0;
        window->f85 = 0;
        window->contentPanel = 0;
        window->contentLists = 0;
        window->numberRow = 0;
        window->hitRegion = 0;
        window->ff8 = 0;
        window->resourceLoadGroup = 0;
        window->fc_0 = 0;
        window->fc_1 = 0;
        window->fc_2 = 1;
        window->fc_3 = initArgs->f4_0;
        window->fc_4 = initArgs->f4_1;
        window->actionDelayCounter = 0;
        window->fc_5 = 0;
        window->fc_6 = 0;
        UiObj_SetRect(window, 0, 0, 0x100, 0xc0);
        if (MenuWidget_ConfigureCompositeMenu(window, initArgs->f0, initArgs->f2, message->auxArgument) == 0) {
            UiObj_ShowTree(window);
        }
        break;
    }
    case 7: {
        MenuWidgetContentUpdateStorage contentUpdate;
        if (window->fc_1) {
        MI_CpuFill8(&contentUpdate, 0, 0x20);
        if (window->pageIndex >= window->pageCount) {
            window->pageIndex = window->pageCount - 1;
        }
        contentUpdate.f0 = 0;
        contentUpdate.f1 = window->f84;
        contentUpdate.f2 = MenuWidget_GetCompositePageView(window->f84, window->pageIndex);
        contentUpdate.f4 = window->f86;
        MenuWidget_GetCompositeStringTable(window, &contentUpdate.stringTable, &contentUpdate.fc);
        contentUpdate.secondaryIconSourceData = 0;
        if (window->fd0 != 9) {
            contentUpdate.secondaryIconSourceData = (u32)window + 0xb0;
        }
        contentUpdate.iconSourceData = (u32)window + 0x92;
        contentUpdate.previewResourceLoadGroup = (u32)window->resourceLoadGroup;
        MenuWidget_CopyContentListsParameters(window->contentLists, &contentUpdate);
        MenuWidget_RefreshContentLists(window->contentLists);
        if (window->numberRow != 0) {
            MenuWidget_SetNumberRowValue(window->numberRow, window->pageCount);
            MenuWidget_UpdateNumberRowImage(window->numberRow, window->pageIndex);
        }
        window->fc_1 = 0;
        } else {
            UiObj_ShowTree(window);
        }
        break;
    }
    case 3: {
        u8 r4;
        u32 secondarySourceData;
        u32 d, e;
        r4 = MenuWidget_GetCompositePageView(window->f84, window->pageIndex);
        secondarySourceData = 0;
        window->f85 = secondarySourceData;
        if (window->contentPanel != 0) {
            MenuWidget_Dismiss(window->contentPanel);
        }
        window->contentPanel = MenuWidget_CreateContentPanel(window->f84, window->f86);
        if (!window->fc_4) {
            if (window->contentLists != 0) {
                MenuWidget_Dismiss(window->contentLists);
            }
            MenuWidget_GetCompositeStringTable(window, &d, &e);
            if (window->fd0 != 9) {
                secondarySourceData = (u32)window + 0xb0;
            }
            window->contentLists = MenuWidget_CreateContentLists(window->f84, r4, window->f86, d, e, *((u8 *)window + 0x91), (u32)window + 0x92, secondarySourceData, (u32)window->resourceLoadGroup);
            if (window->pageCount > 1) {
                if (window->numberRow != 0) {
                    MenuWidget_Dismiss(window->numberRow);
                }
                window->numberRow = MenuWidget_CreateNumberRow(window->pageCount, window->pageIndex);
            }
            if (window->fc_3) {
                if (window->hitRegion != 0) {
                    MenuWidget_Dismiss(window->hitRegion);
                }
                window->hitRegion = MenuWidget_CreateHitRegion();
            }
        }
        if (window != 0) {
            window->f78 &= ~0x80;
        }
        break;
    }
    case 8:
        if (!window->fc_1) {
            if (!window->childrenReady) {
                u32 allReady = 1;
                if (window->contentPanel != 0 && MenuWidget_IsReady(window->contentPanel) == 0) allReady = 0;
                if (window->contentLists != 0 && MenuWidget_IsReady(window->contentLists) == 0) allReady = 0;
                if (window->numberRow != 0 && MenuWidget_IsReady(window->numberRow) == 0) allReady = 0;
                if (window->hitRegion != 0 && MenuWidget_IsReady(window->hitRegion) == 0) allReady = 0;
                window->childrenReady = allReady;
            }
            if (window->actionDelayCounter != 0) {
                window->actionDelayCounter--;
                if (window->actionDelayCounter == 0) {
                    MenuWidget_CreateCompositeChoiceWindow(window, window->deferredAction);
                }
            } else if (window->ff8 != 0) {
                MenuWidget_ProcessCompositeChoiceResult(window);
            } else if (window->f80_1) {
                if (window->contentPanel != 0) MenuWidget_CloseTree(window->contentPanel);
                if (window->contentLists != 0) MenuWidget_CloseTree(window->contentLists);
                if (window->numberRow != 0) MenuWidget_CloseTree(window->numberRow);
                if (window->hitRegion != 0) MenuWidget_CloseTree(window->hitRegion);
                window->f80_1 = 0;
                window->fc_0 = 1;
            } else if (window->fc_0) {
                if (window->contentPanel != 0) window->contentPanel = MenuWidget_PollClosedObject(window->contentPanel);
                if (window->contentLists != 0) window->contentLists = MenuWidget_PollClosedObject(window->contentLists);
                if (window->numberRow != 0) window->numberRow = MenuWidget_PollClosedObject(window->numberRow);
                if (window->hitRegion != 0) window->hitRegion = MenuWidget_PollClosedObject(window->hitRegion);
                if (window->contentPanel == 0 && window->contentLists == 0 && window->numberRow == 0 && window->hitRegion == 0) {
                    window->fc_0 = 0;
                    UiObj_HideTree(window);
                }
            }
        }
        break;
    case 12:
        if (window->fc_2 && !window->fc_1 && !window->fc_4 && window->actionDelayCounter == 0) {
            MenuWidget_HandleCompositeMenuInput(window);
        }
        break;
    case 16:
        window->fd2 = message->argument;
        break;
    case 17:
        window->fd2 = -1;
        break;
    case 4:
        if (window != 0) {
            window->f78 |= 0x80;
        }
        break;
    case 6:
        window->f80_3 = 1;
        if (window->f80_4) {
            UiObj_Destroy(window);
            window->f80_4 = 0;
        }
        break;
    case 2:
        data_ov007_02142970.fc = 0;
        if (window->contentPanel != 0) {
            UiObj_Destroy(window->contentPanel);
            window->contentPanel = 0;
        }
        if (window->contentLists != 0) {
            UiObj_Destroy(window->contentLists);
            window->contentLists = 0;
        }
        if (window->numberRow != 0) {
            UiObj_Destroy(window->numberRow);
            window->numberRow = 0;
        }
        if (window->hitRegion != 0) {
            UiObj_Destroy(window->hitRegion);
            window->hitRegion = 0;
        }
        if (window->resourceLoadGroup != 0) {
            ResourceLoad_RequestDestroy(window->resourceLoadGroup);
            window->resourceLoadGroup = 0;
        }
        break;
    default:
        return Stub_ReturnZero(window, 0);
    }
    return 0;
}
