#include "types.h"

typedef struct MenuWidgetLayoutRectAccess { u8 pad[4]; s16 x; s16 y; u16 width; u16 height; } MenuWidgetLayoutRectAccess;

typedef struct MenuWidgetListChildAccess {
    u8 pad0[0x7c];
    u8 *childWindow;
    u32 f80_0 : 1;
    u32 f80_rest : 31;
    u8 pad84[0xa8 - 0x84];
} MenuWidgetListChildAccess;

typedef struct MenuWidgetContentListsAccess {
    u8 pad0[0x7c];
    u8 f7c;
    u8 pad7d[3];
    s32 f80_0 : 1;
    s32 f80_1 : 1;
    s32 f80_2 : 1;
    s32 f80_3 : 1;
    s32 f80_4 : 1;
    s32 f80_5 : 1;
    u32 f80_rest : 26;
    u8 f84;
    u8 f85;
    u8 f86;
    u8 f87;
    u8 pad88[0x1d0 - 0x88];
    u16 f1d0;
    u16 panelMessageId;
    u8 f1d4;
    u8 textPanelId;
    u8 pad1d6[0x2e8 - 0x1d6];
    void *iconTextureBuffer;
    u32 f2ec_0 : 1;
    s32 f2ec_1 : 1;
    s32 f2ec_2 : 1;
    s32 f2ec_3 : 1;
    s32 f2ec_4 : 1;
    s32 f2ec_5 : 1;
    u32 f2ec_rest : 26;
    u8 pad2f0[0x309 - 0x2f0];
    u8 previewCount;
    u8 f30a;
    u8 pad30b[0x3f0 - 0x30b];
    u8 *previewListState;
    u8 pad3f4[0x3fc - 0x3f4];
    void *attachedTextRow;
    void *resourceLoadGroup;
    void *previewResourceLoadGroup;
} MenuWidgetContentListsAccess;

typedef struct MenuWidgetContentListsEvent { u32 type; u32 argument; } MenuWidgetContentListsEvent;
typedef struct MenuWidgetContentInitPrefix { u8 f0; u8 pad1[3]; u16 f4; } MenuWidgetContentInitPrefix;

typedef struct { u16 h[8]; } MenuWidgetTransitionWords;

typedef struct L {
    u8 b[2];
    u16 h[2];
    MenuWidgetTransitionWords arr;
    u16 pad;
    struct { u8 a; u8 b; u8 pad[2]; u32 w; } buf[4];
    struct { u8 a; u8 b; u8 pad[2]; u32 w; } m;
    u8 rest[0x18];
} L;

extern u8 data_ov007_0214260c[];
extern u8 gMenuWidgetListRowVisibilityGroup0Storage[];
extern u8 data_ov007_02142970[];
extern u16 gMenuWidgetContentListsTransitions[];

extern void MI_CpuFill8(void *, u32, u32);
extern void UiElements_SetTextBufferSlotBlockCount(void *, u32);
extern void *MenuWidget_GetTimedEntryFlowLayoutResource(void);
extern void *MenuWidget_GetGridContentFlowLayoutResource(void);
extern void *ClanPub_GetResource(void);
extern void *UiElements_BuildFromLayout(void *a, void *b, u32 c, void *d);
extern void UiObj_SetRect(void *o, s32 a, s32 b, u32 c, u32 d);
extern u32 *UiElement_FindById(void *, u32);
extern void UiElement_SetVisibleWithChildren(void *, u32);
extern void MenuWidget_CopyContentListsParameters(void *, void *);
extern u8 MenuWidget_BuildPreviewUnitLoadDescriptors(u32, void *, void *, u32);
extern u32 Mem_AllocFromHeap(u32, u32, u32, u32);
extern void Mem_Free(void *);
extern void *ResourceLoad_Start(void *, u32, void *);
extern void UiTextPanel_SetGroupOffset(u32, u32, u32);
extern void UiTextPanel_Show(u32, u32, u32, u32);
extern void MenuWidget_RefreshContentLists(void *);
extern void UiObj_ConfigureTransitions(void *, void *);
extern void UiObj_ShowTree(void *);
extern u32 ClanPub_AreWindowEntryLeadSlotsPopulatedWithStateExclusions(void);
extern u32 MenuWidget_CreateTextRow(u32, u32, u32);
extern void MenuWidget_SetAttachedTextRowVisibility(void *, u32);
extern void HitRects_Register(void *);
extern void MenuWidget_SetUnitPreviewVisibility(void *, u32);
extern void UiObj_HideTree(void *);
extern void UiElement_UpdateImagePolygonIds(void *);
extern void MenuWidget_HandleListFocusInput(void *);
extern void UiList_SetScrollAndSelection(void *, u32, u32, u32);
extern void HitRects_Unregister(void *);
extern void MenuWidget_CloseTree(void *);
extern void Sound_PlayMenuEffect(u32);
extern void UiTextPanel_HideById(u32);
extern void UiObj_Destroy(void *);
extern void MenuWidget_Destroy(void *);
extern void ResourceLoad_RequestDestroy(void *);
extern u32 Stub_ReturnZero(void *, u32);

static inline void fr(void *p) { if (p != 0) Mem_Free(p); }

#pragma opt_strength_reduction off
u32 MenuWidget_HandleContentListsMessage(MenuWidgetContentListsAccess *window, MenuWidgetContentListsEvent *message)
{
    struct { u8 a; u8 b; u8 pad[2]; u32 w; } loadDescriptors[4];
    struct { u8 a; u8 b; u8 pad[2]; u32 w; } buf[4];
    u16 transitionWords[8];
    u16 elementIds[2];
    u8 routeValues[2];
    switch (message->type) {
    case 1: {
        void *layoutResource;
        u32 elementIndex;
        MenuWidgetContentInitPrefix *initArgs;
        MenuWidgetLayoutRectAccess *layoutRect;
        u8 descriptorCount;
        elementIds[0] = *(u16 *)(data_ov007_0214260c + 0xca);
        elementIds[1] = *(u16 *)(data_ov007_0214260c + 0xcc);
        routeValues[0] = gMenuWidgetListRowVisibilityGroup0Storage[0x3ce];
        routeValues[1] = gMenuWidgetListRowVisibilityGroup0Storage[0x3cf];
        descriptorCount = 0;
        initArgs = (MenuWidgetContentInitPrefix *)message->argument;
        MI_CpuFill8((u8 *)window + 0x3e4, descriptorCount, 0x10);
        MI_CpuFill8((u8 *)window + 0x3f4, descriptorCount, 4);
        if (window != 0) {
            UiElements_SetTextBufferSlotBlockCount((u8 *)window + 0x24, descriptorCount);
        }
        switch (data_ov007_02142970[0]) {
        case 0:
            layoutResource = MenuWidget_GetTimedEntryFlowLayoutResource();
            break;
        case 1:
            layoutResource = MenuWidget_GetGridContentFlowLayoutResource();
            break;
        case 2:
            layoutResource = ClanPub_GetResource();
            break;
        default:
            layoutResource = 0;
            break;
        }
        if (window == 0) layoutRect = 0;
        else layoutRect = UiElements_BuildFromLayout((u8 *)window + 0x24, layoutResource, 2, window);
        UiObj_SetRect(window, layoutRect->x, layoutRect->y, layoutRect->width, layoutRect->height);
        UiElement_FindById((u8 *)window + 0x24, 0x15)[2] &= ~0x400000;
        elementIndex = 0;
        goto lc;
    lb1:
        {
            void *element = UiElement_FindById((u8 *)window + 0x24, elementIds[elementIndex]);
            u32 visible = 0;
            if (initArgs->f0 == 0) {
                visible = 0;
                if (routeValues[elementIndex] == data_ov007_02142970[1]) {
                    visible = 1;
                }
            }
            UiElement_SetVisibleWithChildren(element, (u8)visible);
        }
        elementIndex++;
    lc:
        if (elementIndex < 2) goto lb1;
        window->f7c = 6;
        *(u32 *)((u8 *)window + 0x80) = 0;
        *(u32 *)((u8 *)window + 0x2ec) = 0;
        window->f2ec_5 = 0;
        window->attachedTextRow = 0;
        MenuWidget_CopyContentListsParameters(window, initArgs);
        window->textPanelId = 0x61;
        window->f1d4 = 0x62;
        window->panelMessageId = 0x23de;
        window->f1d0 = 0xffff;
        switch (window->f86) {
        case 1:
        case 2:
        case 6:
            window->f1d0 = 0x23da;
            break;
        case 4:
        case 5:
            window->f1d0 = 0x23db;
            break;
        }
        window->f85 = 0;
        window->f2ec_1 = 1;
        window->f2ec_2 = 0;
        if (window->f84 == 1) {
            window->iconTextureBuffer = 0;
            descriptorCount = MenuWidget_BuildPreviewUnitLoadDescriptors(initArgs->f4, loadDescriptors, buf, 4);
        } else {
            switch (window->f86) {
            case 0:
            case 7:
                window->iconTextureBuffer = 0;
                break;
            default:
                window->iconTextureBuffer = (void *)Mem_AllocFromHeap(5, 0x300, 5, 0);
                break;
            }
            loadDescriptors[0].a = 0xb;
            loadDescriptors[0].b = 0xff;
            loadDescriptors[0].w = 5;
            descriptorCount++;
        }
        window->resourceLoadGroup = ResourceLoad_Start(loadDescriptors, descriptorCount, window);
        if (window->previewResourceLoadGroup == 0) {
            window->previewResourceLoadGroup = window->resourceLoadGroup;
        }
        break;
    }
    case 7: {
        UiTextPanel_SetGroupOffset(0, 0, 0);
        UiTextPanel_SetGroupOffset(2, 0, 0xad);
        if (window->panelMessageId != 0xffff) {
            UiTextPanel_Show(0, window->textPanelId, window->panelMessageId, 0);
        }
        MenuWidget_RefreshContentLists(window);
        *(MenuWidgetTransitionWords *)transitionWords = *(MenuWidgetTransitionWords *)gMenuWidgetContentListsTransitions;
        UiObj_ConfigureTransitions(window, transitionWords);
        UiObj_ShowTree(window);
        break;
    }
    case 3:
        if (data_ov007_02142970[0] == 2 && ClanPub_AreWindowEntryLeadSlotsPopulatedWithStateExclusions() != 0) {
            window->attachedTextRow = (void *)MenuWidget_CreateTextRow((u8)(window->previewCount - 1), 0x4310, 0);
            if (window->f30a == 0xff) {
                MenuWidget_SetAttachedTextRowVisibility(window, 1);
            }
        }
        if (window->f30a == 0xff) {
            window->f30a = 0;
        }
        break;
    case 5:
        if (window->f84 == 1) {
            HitRects_Register((u8 *)window + 0x8c);
        }
        window->f80_0 = 1;
        break;
    case 8: {
        u32 v = 1;
        if (!window->f80_0) {
            v = 0;
        } else if (!window->f2ec_1) {
            v = 0;
        } else if (window->f87 != 3) {
            v = 0;
        }
        MenuWidget_SetUnitPreviewVisibility(window, v);
        if (window->f80_1) {
            UiObj_HideTree(window);
            window->f80_1 = 0;
        }
        break;
    }
    case 10:
        if (data_ov007_02142970[0] != 2 && window->previewListState != 0) {
            MenuWidgetListChildAccess *previewList = (MenuWidgetListChildAccess *)window->previewListState;
            UiElement_UpdateImagePolygonIds(UiElement_FindById((previewList ? previewList->childWindow : 0) + 0x24, 0));
        }
        break;
    case 12:
        if (!window->f80_5 && window->f80_0 && window->f85 == 0 && window->f87 == 3) {
            MenuWidget_HandleListFocusInput(window);
        }
        break;
    case 13:
        if (window->f84 == 1) {
            switch (message->argument) {
            case 0x8000:
                if (window->f2ec_4 && window->f2ec_2 && window->attachedTextRow != 0) {
                    window->f2ec_4 = 0;
                    MenuWidget_SetAttachedTextRowVisibility(window, 0);
                }
                window->f85 = 6;
                break;
            case 0x8001:
                if (window->f2ec_2) {
                    s16 *listValues;
                    s32 linearIndex;
                    window->f2ec_4 = 1;
                    listValues = (s16 *)window->previewListState;
                    if (listValues == 0) {
                        linearIndex = 0;
                    } else {
                        linearIndex = listValues[0x9e / 2] * (listValues[0xa6 / 2] + listValues[0xa4 / 2]) + (listValues[0xa8 / 2] + listValues[0xa2 / 2]);
                    }
                    UiList_SetScrollAndSelection(listValues, 0, linearIndex, 1);
                    if (window->previewListState != 0) {
                        window->previewListState[0xb9] = 8;
                    }
                } else {
                    if (window->previewListState != 0) {
                        window->previewListState[0xb9] = 1;
                    }
                    window->f85 = 7;
                }
                break;
            case 0x8002:
                window->f85 = 2;
                break;
            }
        }
        break;
    case 4:
        HitRects_Unregister((u8 *)window + 0x8c);
        if (window->attachedTextRow != 0) {
            MenuWidget_CloseTree(window->attachedTextRow);
        }
        if (window->f84 != 1 && !window->f2ec_3) {
            Sound_PlayMenuEffect(4);
        }
        UiTextPanel_HideById(window->textPanelId);
        break;
    case 6:
        UiTextPanel_SetGroupOffset(0, 0, 0);
        UiTextPanel_SetGroupOffset(2, 0, 0xad);
        window->f80_3 = 1;
        if (window->f80_4) {
            UiObj_Destroy(window);
        }
        break;
    case 2:
        if (window->attachedTextRow != 0) {
            MenuWidget_Destroy(window->attachedTextRow);
            window->attachedTextRow = 0;
        }
        if (window->resourceLoadGroup != 0) {
            ResourceLoad_RequestDestroy(window->resourceLoadGroup);
            window->resourceLoadGroup = 0;
        }
        if (window->iconTextureBuffer != 0) {
            fr(window->iconTextureBuffer);
            window->iconTextureBuffer = 0;
        }
        break;
    default:
        return Stub_ReturnZero(window, 0);
    }
    return 0;
}
