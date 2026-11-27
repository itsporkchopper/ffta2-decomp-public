#include "types.h"

typedef struct NameEntryLayout10WindowView {
    u8 pad0[0x24];
    u8 sub[0x80 - 0x24];
    s32 f0 : 1;
    s32 f1 : 1;
    s32 f2 : 1;
    s32 f3 : 1;
    s32 f4 : 1;
    s32 fpad : 27;
    u8 b84;
} NameEntryLayout10WindowView;

typedef struct NameEntryLayout10MessageView {
    s32 messageId;
    s32 w4;
    s32 layoutResourceId;
} NameEntryLayout10MessageView;

typedef struct NameEntryLayoutRectView {
    u8 pad[4];
    s16 x;
    s16 y;
    u16 width;
    u16 height;
} NameEntryLayoutRectView;

typedef struct NameEntryTransitionStorage {
    u16 descriptorStorage[8];
} NameEntryTransitionStorage;

extern NameEntryTransitionStorage gNameEntryLayout10WindowTransitionPreset;

extern NameEntryLayoutRectView *UiElements_BuildFromLayout(void *, u32, u32, void *);
extern void UiObj_SetRect(NameEntryLayout10WindowView *, s32, s32, u32, u32);
extern void UiObj_ConfigureTransitions(NameEntryLayout10WindowView *, NameEntryTransitionStorage *);
extern void UiObj_ShowTree(NameEntryLayout10WindowView *);
extern void UiObj_HideTree(NameEntryLayout10WindowView *);
extern void UiObj_Destroy(NameEntryLayout10WindowView *);
extern s32 Stub_ReturnZero(NameEntryLayout10WindowView *, u32);

static inline NameEntryLayoutRectView *func_sel(NameEntryLayout10WindowView *window, u32 layoutResourceId) {
    if (window == 0) return 0;
    return UiElements_BuildFromLayout(window->sub, layoutResourceId, 0xa, window);
}

s32 NameEntry_HandleLayout10WindowMessage(NameEntryLayout10WindowView *window, NameEntryLayout10MessageView *message)
{
    NameEntryLayoutRectView *layoutRect;
    NameEntryTransitionStorage transitions;

    switch (message->messageId) {
    case 1:
        window->b84 = message->w4;
        layoutRect = func_sel(window, message->layoutResourceId);
        *(u32 *)((u8 *)window + 0x80) = 0;
        UiObj_SetRect(window, layoutRect->x, layoutRect->y, layoutRect->width, layoutRect->height);
        transitions = gNameEntryLayout10WindowTransitionPreset;
        UiObj_ConfigureTransitions(window, &transitions);
        UiObj_ShowTree(window);
        if (window != 0) *(u32 *)((u8 *)window + 0x70) = 0x5208;
        break;
    case 5:
        window->f0 = 1;
        break;
    case 8:
        if (window->f1) {
            UiObj_HideTree(window);
            window->f1 = 0;
        }
        break;
    case 6:
        window->f3 = 1;
        if (window->f4) UiObj_Destroy(window);
        break;
    default:
        return Stub_ReturnZero(window, 0);
    }
    return 0;
}
