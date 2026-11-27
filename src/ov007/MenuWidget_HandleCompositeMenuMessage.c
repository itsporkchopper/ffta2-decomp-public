#include "types.h"

typedef struct MenuWidgetCompositeEvent { u32 type; u32 argument; u32 auxArgument; } MenuWidgetCompositeEvent;
typedef struct MenuWidgetCompositeInitPrefix {
    u8 menuKind;
    u8 pad1;
    u16 contentId;
    s32 hitRegionEnabled : 1;
    s32 contentPanelOnly : 1;
    s32 f4_rest : 30;
} MenuWidgetCompositeInitPrefix;

typedef struct MenuWidgetContentUpdateStorage {
    u8 contentMode, menuKind, pageView, pad3;
    u16 contentId, pad6;
    u32 stringTable, fc;
    u32 f10, iconSourceData, secondaryIconSourceData, previewResourceLoadGroup;
} MenuWidgetContentUpdateStorage;

typedef struct MenuWidgetCompositeAccess {
    u8 pad0[0x78];
    u32 uiObjectFlags;
    u8 widgetKind;
    u8 pad7d[3];
    s32 childrenReady : 1;
    s32 closeRequested : 1;
    s32 f80_2 : 1;
    s32 closed : 1;
    s32 destroyWhenClosed : 1;
    u32 f80_rest : 27;
    u8 menuKind;
    u8 resultCode;
    u16 contentId;
    u8 pageIndex;
    u8 pageCount;
    u8 pad8a[0xd0 - 0x8a];
    u8 entryGroupResultCode;
    u8 deferredAction;
    s16 choiceResult;
    u16 actionDelayCounter;
    u8 padd6[0xe8 - 0xd6];
    void *contentPanel;
    void *contentLists;
    void *numberRow;
    void *hitRegion;
    void *choiceWindow;
    s32 childrenClosePending : 1;
    s32 contentRefreshPending : 1;
    s32 inputEnabled : 1;
    s32 hitRegionEnabled : 1;
    s32 contentPanelOnly : 1;
    s32 fc_5 : 1;
    s32 fc_6 : 1;
    u32 fc_rest : 25;
    void *resourceLoadGroup;
} MenuWidgetCompositeAccess;

extern struct { u8 f0; u8 f1; u8 pad[10]; void *fc; } gMenuWidgetResourceSource;

extern void UiObj_SetRect(void *object, s32 x, s32 y, u32 width, u32 height);
extern u32 MenuWidget_ConfigureCompositeMenu(void *compositeMenu, u32 menuKind, u32 contentId, u32 initialPageSelection);
extern void UiObj_ShowTree(void *object);
extern void MI_CpuFill8(void *destination, u32 fillValue, u32 byteCount);
extern u8 MenuWidget_GetCompositePageView(u32 menuKind, u32 pageIndex);
extern void MenuWidget_GetCompositeStringTable(void *compositeMenu, void *stringTableOut, void *b);
extern void MenuWidget_CopyContentListsParameters(void *contentLists, void *parameters);
extern void MenuWidget_RefreshContentLists(void *contentLists);
extern void MenuWidget_SetNumberRowValue(void *numberRow, u32 value);
extern void MenuWidget_UpdateNumberRowImage(void *numberRow, u32 imageOffset);
extern void MenuWidget_Dismiss(void *widget);
extern void *MenuWidget_CreateContentPanel(u32 menuKind, u32 contentId);
extern void *MenuWidget_CreateContentLists(u8 menuKind, u8 pageView, u16 contentId, u32 stringTable, u32 e, u8 stringListInitialIndex, u32 iconSourceData, u32 secondaryIconSourceData, u32 previewResourceLoadGroup);
extern void *MenuWidget_CreateNumberRow(u32 value, u32 imageOffset);
extern void *MenuWidget_CreateHitRegion(void);
extern u32 MenuWidget_IsReady(void *widget);
extern void MenuWidget_CreateCompositeChoiceWindow(void *compositeMenu, u32 choiceKind);
extern void MenuWidget_ProcessCompositeChoiceResult(void *compositeMenu);
extern void MenuWidget_CloseTree(void *widget);
extern void *MenuWidget_PollClosedObject(void *widget);
extern void UiObj_HideTree(void *object);
extern void MenuWidget_HandleCompositeMenuInput(void *compositeMenu);
extern void UiObj_Destroy(void *object);
extern void ResourceLoad_RequestDestroy(void *loadGroup);
extern u32 Stub_ReturnZero(void *o, u32 a);

u32 MenuWidget_HandleCompositeMenuMessage(MenuWidgetCompositeAccess *window, MenuWidgetCompositeEvent *message)
{
    switch (message->type) {
    case 1: {
        MenuWidgetCompositeInitPrefix *initArgs = (MenuWidgetCompositeInitPrefix *)message->argument;
        gMenuWidgetResourceSource.fc = window;
        window->widgetKind = 4;
        *(u32 *)((u8 *)window + 0x80) = 0;
        window->resultCode = 0;
        window->contentPanel = 0;
        window->contentLists = 0;
        window->numberRow = 0;
        window->hitRegion = 0;
        window->choiceWindow = 0;
        window->resourceLoadGroup = 0;
        window->childrenClosePending = 0;
        window->contentRefreshPending = 0;
        window->inputEnabled = 1;
        window->hitRegionEnabled = initArgs->hitRegionEnabled;
        window->contentPanelOnly = initArgs->contentPanelOnly;
        window->actionDelayCounter = 0;
        window->fc_5 = 0;
        window->fc_6 = 0;
        UiObj_SetRect(window, 0, 0, 0x100, 0xc0);
        if (MenuWidget_ConfigureCompositeMenu(window, initArgs->menuKind, initArgs->contentId, message->auxArgument) == 0) {
            UiObj_ShowTree(window);
        }
        break;
    }
    case 7: {
        MenuWidgetContentUpdateStorage contentUpdate;
        if (window->contentRefreshPending) {
        MI_CpuFill8(&contentUpdate, 0, 0x20);
        if (window->pageIndex >= window->pageCount) {
            window->pageIndex = window->pageCount - 1;
        }
        contentUpdate.contentMode = 0;
        contentUpdate.menuKind = window->menuKind;
        contentUpdate.pageView = MenuWidget_GetCompositePageView(window->menuKind, window->pageIndex);
        contentUpdate.contentId = window->contentId;
        MenuWidget_GetCompositeStringTable(window, &contentUpdate.stringTable, &contentUpdate.fc);
        contentUpdate.secondaryIconSourceData = 0;
        if (window->entryGroupResultCode != 9) {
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
        window->contentRefreshPending = 0;
        } else {
            UiObj_ShowTree(window);
        }
        break;
    }
    case 3: {
        u8 pageView;
        u32 secondarySourceData;
        u32 stringTableAddress, e;
        pageView = MenuWidget_GetCompositePageView(window->menuKind, window->pageIndex);
        secondarySourceData = 0;
        window->resultCode = secondarySourceData;
        if (window->contentPanel != 0) {
            MenuWidget_Dismiss(window->contentPanel);
        }
        window->contentPanel = MenuWidget_CreateContentPanel(window->menuKind, window->contentId);
        if (!window->contentPanelOnly) {
            if (window->contentLists != 0) {
                MenuWidget_Dismiss(window->contentLists);
            }
            MenuWidget_GetCompositeStringTable(window, &stringTableAddress, &e);
            if (window->entryGroupResultCode != 9) {
                secondarySourceData = (u32)window + 0xb0;
            }
            window->contentLists = MenuWidget_CreateContentLists(window->menuKind, pageView, window->contentId, stringTableAddress, e, *((u8 *)window + 0x91), (u32)window + 0x92, secondarySourceData, (u32)window->resourceLoadGroup);
            if (window->pageCount > 1) {
                if (window->numberRow != 0) {
                    MenuWidget_Dismiss(window->numberRow);
                }
                window->numberRow = MenuWidget_CreateNumberRow(window->pageCount, window->pageIndex);
            }
            if (window->hitRegionEnabled) {
                if (window->hitRegion != 0) {
                    MenuWidget_Dismiss(window->hitRegion);
                }
                window->hitRegion = MenuWidget_CreateHitRegion();
            }
        }
        if (window != 0) {
            window->uiObjectFlags &= ~0x80;
        }
        break;
    }
    case 8:
        if (!window->contentRefreshPending) {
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
            } else if (window->choiceWindow != 0) {
                MenuWidget_ProcessCompositeChoiceResult(window);
            } else if (window->closeRequested) {
                if (window->contentPanel != 0) MenuWidget_CloseTree(window->contentPanel);
                if (window->contentLists != 0) MenuWidget_CloseTree(window->contentLists);
                if (window->numberRow != 0) MenuWidget_CloseTree(window->numberRow);
                if (window->hitRegion != 0) MenuWidget_CloseTree(window->hitRegion);
                window->closeRequested = 0;
                window->childrenClosePending = 1;
            } else if (window->childrenClosePending) {
                if (window->contentPanel != 0) window->contentPanel = MenuWidget_PollClosedObject(window->contentPanel);
                if (window->contentLists != 0) window->contentLists = MenuWidget_PollClosedObject(window->contentLists);
                if (window->numberRow != 0) window->numberRow = MenuWidget_PollClosedObject(window->numberRow);
                if (window->hitRegion != 0) window->hitRegion = MenuWidget_PollClosedObject(window->hitRegion);
                if (window->contentPanel == 0 && window->contentLists == 0 && window->numberRow == 0 && window->hitRegion == 0) {
                    window->childrenClosePending = 0;
                    UiObj_HideTree(window);
                }
            }
        }
        break;
    case 12:
        if (window->inputEnabled && !window->contentRefreshPending && !window->contentPanelOnly && window->actionDelayCounter == 0) {
            MenuWidget_HandleCompositeMenuInput(window);
        }
        break;
    case 16:
        window->choiceResult = message->argument;
        break;
    case 17:
        window->choiceResult = -1;
        break;
    case 4:
        if (window != 0) {
            window->uiObjectFlags |= 0x80;
        }
        break;
    case 6:
        window->closed = 1;
        if (window->destroyWhenClosed) {
            UiObj_Destroy(window);
            window->destroyWhenClosed = 0;
        }
        break;
    case 2:
        gMenuWidgetResourceSource.fc = 0;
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
