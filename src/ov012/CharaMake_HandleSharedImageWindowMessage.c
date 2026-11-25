#include "types.h"

extern u8 *UiElements_BuildFromLayout(u8 *, u32, u32, u8 *);
extern u8 *UiElement_FindById(u8 *, u32);
extern void UiElement_SetVisibleWithChildren(u8 *, u8);
extern void func_020afbc0(u8 *, u8);
extern void UiElement_UpdateImagePolygonIds(u8 *);
extern void UiElement_ClearImagePolygonIds(u8 *);
extern void UiObj_SetRect(u8 *, s32, s32, s32, s32);
extern s32 Stub_ReturnZero(u8 *, s32);

s32 CharaMake_HandleSharedImageWindowMessage(u8 *self, u32 *msg) {
    u8 *x;
    u8 *o;
    switch (msg[0]) {
    case 1: {
        u32 *s = (u32 *)msg[2];
        u32 id = msg[1];
        u32 k;
        *(u32 *)(self + 0x7c) = s[5];
        *(u32 *)(self + 0x80) = s[1];
        *(u32 *)(self + 0x84) = s[2];
        k = s[0];
        x = self ? UiElements_BuildFromLayout(self + 0x24, id, k, self) : 0;
        o = UiElement_FindById(self + 0x24, *(u32 *)(self + 0x80));
        UiElement_SetVisibleWithChildren(o, 0);
        UiObj_SetRect(self, *(s16 *)(x + 4), *(s16 *)(x + 6), *(u16 *)(x + 8), *(u16 *)(x + 0xa));
        break;
    }
    case 8:
        o = UiElement_FindById(self + 0x24, *(u32 *)(self + 0x80));
        UiElement_SetVisibleWithChildren(o, *(s8 *)(*(u8 **)(self + 0x7c) + 0x2c) > 0);
        if (*(s8 *)(*(u8 **)(self + 0x7c) + 0x2c) > 0) {
            func_020afbc0(o, *(s8 *)(*(u8 **)(self + 0x7c) + 0x2c));
            UiElement_UpdateImagePolygonIds(o);
        } else {
            UiElement_ClearImagePolygonIds(o);
        }
        break;
    default:
        return Stub_ReturnZero(self, 0);
    }
    return 0;
}
