#include "types.h"

typedef struct { u8 pad[0xc4]; s32 pp : 4; s32 f : 1; } P;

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
        u32 *s = (u32 *)msg[2];
        u32 id = msg[1];
        u32 k;
        u8 *x;
        u8 *o;
        *(u32 *)(self + 0x80) = s[5];
        k = s[0];
        x = self ? UiElements_BuildFromLayout(self + 0x24, id, k, self) : 0;
        o = UiElement_FindById(self + 0x24, s[3]);
        *(u32 *)(self + 0x7c) = *(u32 *)(o + 0x14);
        if (s[4] != 0) UiList_SetItemDrawCallback(*(u8 **)(self + 0x7c), s[4]);
        UiObj_SetHitTestEnabled(*(u8 **)(self + 0x7c), 0);
        if (*(u8 **)(self + 0x7c) != 0) *(s8 *)(*(u8 **)(self + 0x7c) + 0xb8) = -1;
        if (*(u8 **)(self + 0x7c) != 0) *(s8 *)(*(u8 **)(self + 0x7c) + 0xba) = -1;
        UiObj_SetRect(self, *(s16 *)(x + 4), *(s16 *)(x + 6), *(u16 *)(x + 8), *(u16 *)(x + 0xa));
        UiList_InitHitRects(*(u8 **)(self + 0x7c), self + 0x84, 0, 0);
        break;
    }
    case 12: {
        u8 *p = *(u8 **)(self + 0x7c);
        s32 a = Pad_GetPressed();
        s32 b = Pad_GetRepeat();
        s32 c = Pad_GetHeld();
        UiList_HandleInput(p, a, b, c, Touch_GetFlags());
        break;
    }
    case 5:
        HitRects_Register(self + 0x84);
        break;
    case 4:
        HitRects_Unregister(self + 0x84);
        break;
    case 8: {
        u8 *p = *(u8 **)(self + 0x7c);
        s32 fl;
        s32 v;
        if (p != 0) fl = ((P *)p)->f != 0;
        else fl = 0;
        v = *(s32 *)(*(u8 **)(self + 0x80) + 0x30);
        if (v != fl) UiObj_SetHitTestEnabled(p, v);
        break;
    }
    case 13:
        switch (msg[1]) {
        case 0x8000:
            break;
        case 0x8001: {
            u8 *d = *(u8 **)(self + 0x80);
            (d + d[0x26])[0x22] = msg[2];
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
