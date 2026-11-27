#pragma opt_lifetimes off
#include "types.h"

typedef struct NameEntryTextSlotsWindowView {
    u8 pad0[0x24];
    u8 sub[0x80 - 0x24];
    s32 f0 : 1;
    s32 f1 : 1;
    s32 f2 : 1;
    s32 f3 : 1;
    s32 f4 : 1;
    s32 fpad : 27;
    u8 b84;
    u8 b85;
    u8 textSlotCount;
    u8 b87;
    u8 pad2[0x8c - 0x88];
    s32 g0 : 1;
    s32 gpad : 31;
    u16 textSlots[9];
    u8 padh[0xb0 - 0xa2];
    u8 bb0;
    u8 bb1;
    u8 padb2[2];
    u8 *textSlotList;
    u32 wb8;
} NameEntryTextSlotsWindowView;

typedef struct NameEntryTextSlotsInitArgs {
    u8 b0;
    u8 pad[3];
    s32 layoutResourceId;
    u32 w8;
} NameEntryTextSlotsInitArgs;

typedef struct NameEntryTextSlotsMessageView {
    s32 messageId;
    NameEntryTextSlotsInitArgs *arg;
} NameEntryTextSlotsMessageView;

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

extern NameEntryTransitionStorage gNameEntryTextSlotsTransitionPreset;

extern u8 *SaveData_GetMetadata(void);
extern void UiElements_SetTextBufferSlotBlockCount(void *, u32);
extern NameEntryLayoutRectView *UiElements_BuildFromLayout(void *, u32, u32, void *);
extern void UiObj_SetRect(NameEntryTextSlotsWindowView *, s32, s32, u32, u32);
extern u8 *UiElement_FindById(void *, u32);
extern void UiList_ConfigureGrid(u8 *, u32, u32, u32);
extern void UiList_SetItemDrawCallback(u8 *, void *);
extern void UiList_AddGridHitRects(u8 *, u32, u32, u32);
extern void Text_Copy(void *, void *);
extern void NameEntry_WriteCharacter(NameEntryTextSlotsWindowView *, void *);
extern void UiObj_ConfigureTransitions(NameEntryTextSlotsWindowView *, NameEntryTransitionStorage *);
extern void UiObj_ShowTree(NameEntryTextSlotsWindowView *);
extern void UiObj_HideTree(NameEntryTextSlotsWindowView *);
extern void UiObj_Destroy(NameEntryTextSlotsWindowView *);
extern s32 Stub_ReturnZero(NameEntryTextSlotsWindowView *, u32);
extern void NameEntry_PrepareTextSlotRow(void);

static inline NameEntryLayoutRectView *func_sel(NameEntryTextSlotsWindowView *window, u32 layoutResourceId) {
    if (window == 0) return 0;
    return UiElements_BuildFromLayout(window->sub, layoutResourceId, 0xf, window);
}

#pragma opt_strength_reduction off
s32 NameEntry_HandleTextSlotsMessage(NameEntryTextSlotsWindowView *window, NameEntryTextSlotsMessageView *message)
{
    NameEntryTextSlotsInitArgs *initArgs;
    NameEntryLayoutRectView *layoutRect;
    NameEntryTransitionStorage transitions;
    u8 *savedText;
    s32 i;
    struct { u8 c; u8 z; } characterText;

    switch (message->messageId) {
    case 1:
        initArgs = message->arg;
        window->b84 = initArgs->b0;
        window->wb8 = initArgs->w8;
        window->b85 = 0;
        window->b87 = 0;
        *(u32 *)((u8 *)window + 0x8c) = 0;
        switch (window->b84) {
        case 0:
            window->textSlotCount = 9;
            savedText = SaveData_GetMetadata() + 0x2c;
            break;
        case 1:
            window->textSlotCount = 9;
            savedText = SaveData_GetMetadata() + 0x18;
            break;
        }
        if (window != 0) UiElements_SetTextBufferSlotBlockCount(window->sub, 2);
        layoutRect = func_sel(window, initArgs->layoutResourceId);
        UiObj_SetRect(window, layoutRect->x, layoutRect->y, layoutRect->width, layoutRect->height);
        window->textSlotList = (u8 *)((u32 *)UiElement_FindById(window->sub, 0xc))[5];
        UiList_ConfigureGrid(window->textSlotList, window->textSlotCount, window->textSlotCount, 0);
        UiList_SetItemDrawCallback(window->textSlotList, NameEntry_PrepareTextSlotRow);
        UiList_AddGridHitRects(window->textSlotList, window->wb8 + 0x98, 1, 4);
        i = 0;
        *(u32 *)((u8 *)window + 0x80) = 0;
        window->bb0 = 1;
        window->bb1 = 0;
        goto c1;
b1:
        Text_Copy(&window->textSlots[i], &window->bb0);
        i++;
c1:
        if (i < window->textSlotCount) goto b1;
        window->b85 = window->textSlotCount;
        i = 0;
        characterText.z = 0;
        goto c2;
b2:
        if (*savedText == 0) goto d2;
        characterText.c = *savedText;
        NameEntry_WriteCharacter(window, &characterText);
        i++;
        savedText++;
c2:
        if (i < window->textSlotCount) goto b2;
d2:
        if (window != 0) window->g0 = 1;
        transitions = gNameEntryTextSlotsTransitionPreset;
        UiObj_ConfigureTransitions(window, &transitions);
        UiObj_ShowTree(window);
        if (window != 0) *(u32 *)((u8 *)window + 0x70) = 0x4650;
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
