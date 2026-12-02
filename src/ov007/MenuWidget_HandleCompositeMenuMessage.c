#include "menu_widget_kinds.h"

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


extern struct { u8 f0; u8 f1; u8 pad[10]; void *compositeMenu; } gMenuWidgetResourceSource;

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

u32 MenuWidget_HandleCompositeMenuMessage(MenuWidgetCompositeMenu *window, MenuWidgetCompositeEvent *message)
{
    switch (message->type) {
    case 1: {
        MenuWidgetCompositeInitPrefix *initArgs = (MenuWidgetCompositeInitPrefix *)message->argument;
        gMenuWidgetResourceSource.compositeMenu = window;
        window->widget.kind = MENU_WIDGET_KIND_COMPOSITE_MENU;
        window->widget.lifecycleWord = 0;
        window->resultCode = 0;
        window->contentPanel = 0;
        window->contentLists = 0;
        window->numberRow = 0;
        window->hitRegion = 0;
        window->choiceWindow = 0;
        window->resourceLoadGroup = 0;
        window->flags.childrenClosePending = 0;
        window->flags.contentRefreshPending = 0;
        window->flags.inputEnabled = 1;
        window->flags.hitRegionEnabled = initArgs->hitRegionEnabled;
        window->flags.contentPanelOnly = initArgs->contentPanelOnly;
        window->choiceDelayCounter = 0;
        window->flags.unk_fc_5 = 0;
        window->flags.unk_fc_6 = 0;
        UiObj_SetRect(window, 0, 0, 0x100, 0xc0);
        if (MenuWidget_ConfigureCompositeMenu(window, initArgs->menuKind, initArgs->contentId, message->auxArgument) == 0) {
            UiObj_ShowTree(window);
        }
        break;
    }
    case 7: {
        MenuWidgetContentUpdateStorage contentUpdate;
        if (window->flags.contentRefreshPending) {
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
        if (window->entryDeficitCode != 9) {
            contentUpdate.secondaryIconSourceData = (u32)&window->entryGroupDisplayData;
        }
        contentUpdate.iconSourceData = (u32)&window->entryResultValues;
        contentUpdate.previewResourceLoadGroup = (u32)window->resourceLoadGroup;
        MenuWidget_CopyContentListsParameters(window->contentLists, &contentUpdate);
        MenuWidget_RefreshContentLists(window->contentLists);
        if (window->numberRow != 0) {
            MenuWidget_SetNumberRowValue(window->numberRow, window->pageCount);
            MenuWidget_UpdateNumberRowImage(window->numberRow, window->pageIndex);
        }
        window->flags.contentRefreshPending = 0;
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
        if (!window->flags.contentPanelOnly) {
            if (window->contentLists != 0) {
                MenuWidget_Dismiss(window->contentLists);
            }
            MenuWidget_GetCompositeStringTable(window, &stringTableAddress, &e);
            if (window->entryDeficitCode != 9) {
                secondarySourceData = (u32)&window->entryGroupDisplayData;
            }
            window->contentLists = MenuWidget_CreateContentLists(window->menuKind, pageView, window->contentId, stringTableAddress, e, window->initialPageSelection[1], (u32)&window->entryResultValues, secondarySourceData, (u32)window->resourceLoadGroup);
            if (window->pageCount > 1) {
                if (window->numberRow != 0) {
                    MenuWidget_Dismiss(window->numberRow);
                }
                window->numberRow = MenuWidget_CreateNumberRow(window->pageCount, window->pageIndex);
            }
            if (window->flags.hitRegionEnabled) {
                if (window->hitRegion != 0) {
                    MenuWidget_Dismiss(window->hitRegion);
                }
                window->hitRegion = MenuWidget_CreateHitRegion();
            }
        }
        if (window != 0) {
            window->widget.object.flagsWord &= ~0x80;
        }
        break;
    }
    case 8:
        if (!window->flags.contentRefreshPending) {
            if (!window->widget.lifecycleFlags.ready) {
                u32 allReady = 1;
                if (window->contentPanel != 0 && MenuWidget_IsReady(window->contentPanel) == 0) allReady = 0;
                if (window->contentLists != 0 && MenuWidget_IsReady(window->contentLists) == 0) allReady = 0;
                if (window->numberRow != 0 && MenuWidget_IsReady(window->numberRow) == 0) allReady = 0;
                if (window->hitRegion != 0 && MenuWidget_IsReady(window->hitRegion) == 0) allReady = 0;
                window->widget.lifecycleFlags.ready = allReady;
            }
            if (window->choiceDelayCounter != 0) {
                window->choiceDelayCounter--;
                if (window->choiceDelayCounter == 0) {
                    MenuWidget_CreateCompositeChoiceWindow(window, window->choiceKind);
                }
            } else if (window->choiceWindow != 0) {
                MenuWidget_ProcessCompositeChoiceResult(window);
            } else if (window->widget.lifecycleFlags.closeRequested) {
                if (window->contentPanel != 0) MenuWidget_CloseTree(window->contentPanel);
                if (window->contentLists != 0) MenuWidget_CloseTree(window->contentLists);
                if (window->numberRow != 0) MenuWidget_CloseTree(window->numberRow);
                if (window->hitRegion != 0) MenuWidget_CloseTree(window->hitRegion);
                window->widget.lifecycleFlags.closeRequested = 0;
                window->flags.childrenClosePending = 1;
            } else if (window->flags.childrenClosePending) {
                if (window->contentPanel != 0) window->contentPanel = MenuWidget_PollClosedObject(window->contentPanel);
                if (window->contentLists != 0) window->contentLists = MenuWidget_PollClosedObject(window->contentLists);
                if (window->numberRow != 0) window->numberRow = MenuWidget_PollClosedObject(window->numberRow);
                if (window->hitRegion != 0) window->hitRegion = MenuWidget_PollClosedObject(window->hitRegion);
                if (window->contentPanel == 0 && window->contentLists == 0 && window->numberRow == 0 && window->hitRegion == 0) {
                    window->flags.childrenClosePending = 0;
                    UiObj_HideTree(window);
                }
            }
        }
        break;
    case 12:
        if (window->flags.inputEnabled && !window->flags.contentRefreshPending && !window->flags.contentPanelOnly && window->choiceDelayCounter == 0) {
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
            window->widget.object.flagsWord |= 0x80;
        }
        break;
    case 6:
        window->widget.lifecycleFlags.closed = 1;
        if (window->widget.lifecycleFlags.destroyWhenClosed) {
            UiObj_Destroy(window);
            window->widget.lifecycleFlags.destroyWhenClosed = 0;
        }
        break;
    case 2:
        gMenuWidgetResourceSource.compositeMenu = 0;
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
