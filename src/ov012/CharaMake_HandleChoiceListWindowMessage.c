#include "types.h"

typedef struct { u8 pad[0xc4]; s32 pp : 4; s32 f : 1; } ChoiceListFlagAccess;

extern u8 *UiElements_BuildFromLayout(u8 *, u32, u32, u8 *);
extern u8 *UiElement_FindById(u8 *, u32);
extern void UiList_SetItemDrawCallback(u8 *, u32);
extern void UiObj_SetHitTestEnabled(u8 *, s32);
extern void UiObj_SetRect(u8 *, s32, s32, s32, s32);
extern void UiList_InitHitRects(u8 *, u8 *, s32, s32);
extern s32 Pad_GetPressed(void);
extern s32 Pad_GetRepeat(void);
extern s32 Pad_GetHeld(void);
extern s32 Touch_GetFlags(void);
extern void UiList_HandleInput(u8 *, s32, s32, s32, s32);
extern void HitRects_Register(u8 *);
extern void HitRects_Unregister(u8 *);
extern s32 Stub_ReturnZero(u8 *, s32);

s32 CharaMake_HandleChoiceListWindowMessage(u8 *self, u32 *msg) {
    switch (msg[0]) {
    case 1: {
        u32 *windowConfig = (u32 *)msg[2];
        u32 id = msg[1];
        u32 layoutSelector;
        u8 *layoutHeader;
        u8 *listElement;
        *(u32 *)(self + 0x80) = windowConfig[5];
        layoutSelector = windowConfig[0];
        layoutHeader = self ? UiElements_BuildFromLayout(self + 0x24, id, layoutSelector, self) : 0;
        listElement = UiElement_FindById(self + 0x24, windowConfig[3]);
        *(u32 *)(self + 0x7c) = *(u32 *)(listElement + 0x14);
        if (windowConfig[4] != 0) UiList_SetItemDrawCallback(*(u8 **)(self + 0x7c), windowConfig[4]);
        UiObj_SetHitTestEnabled(*(u8 **)(self + 0x7c), 0);
        if (*(u8 **)(self + 0x7c) != 0) *(s8 *)(*(u8 **)(self + 0x7c) + 0xb8) = -1;
        if (*(u8 **)(self + 0x7c) != 0) *(s8 *)(*(u8 **)(self + 0x7c) + 0xba) = -1;
        UiObj_SetRect(self, *(s16 *)(layoutHeader + 4), *(s16 *)(layoutHeader + 6), *(u16 *)(layoutHeader + 8), *(u16 *)(layoutHeader + 0xa));
        UiList_InitHitRects(*(u8 **)(self + 0x7c), self + 0x84, 0, 0);
        break;
    }
    case 12: {
        u8 *list = *(u8 **)(self + 0x7c);
        s32 padPressed = Pad_GetPressed();
        s32 padRepeat = Pad_GetRepeat();
        s32 padHeld = Pad_GetHeld();
        UiList_HandleInput(list, padPressed, padRepeat, padHeld, Touch_GetFlags());
        break;
    }
    case 5:
        HitRects_Register(self + 0x84);
        break;
    case 4:
        HitRects_Unregister(self + 0x84);
        break;
    case 8: {
        u8 *list = *(u8 **)(self + 0x7c);
        s32 currentListFlag;
        s32 choicePending;
        if (list != 0) currentListFlag = ((ChoiceListFlagAccess *)list)->f != 0;
        else currentListFlag = 0;
        choicePending = *(s32 *)(*(u8 **)(self + 0x80) + 0x30);
        if (choicePending != currentListFlag) UiObj_SetHitTestEnabled(list, choicePending);
        break;
    }
    case 13:
        switch (msg[1]) {
        case 0x8000:
            break;
        case 0x8001: {
            u8 *state = *(u8 **)(self + 0x80);
            (state + state[0x26])[0x22] = msg[2];
            UiObj_SetHitTestEnabled(*(u8 **)(self + 0x7c), 0);
            *(s32 *)(*(u8 **)(self + 0x80) + 0x30) = 0;
            *(s32 *)(*(u8 **)(self + 0x80) + 0x34) = 1;
            break;
        }
        case 0x8002:
            break;
        }
        break;
    default:
        return Stub_ReturnZero(self, 0);
    }
    return 0;
}
