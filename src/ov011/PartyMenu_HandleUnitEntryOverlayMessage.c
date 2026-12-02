#include "types.h"

extern char gPartyMenuEntryTextureName[];
extern void *UiTexture_FindByName(void *);
extern u8 *UiTexture_GetRect(void *, s32);
extern void Map_GetViewPosition(void *, void *);
extern void UiObj_SetRect(void *, s32, s32, s32, s32);
extern void UiObj_ShowTree(void *);
extern s32 Unit_GetProperty(void *, s32);
extern void UiTexture_DrawIndexedRect(void *, s32, s32, s32, s32, s32, s32, s32);
extern s32 Stub_ReturnZero(void *, s32);

static inline s32 chk(void *unit) {
    return (Unit_GetProperty(unit, 8) & 0x200) != 0;
}

#pragma opt_strength_reduction off
s32 PartyMenu_HandleUnitEntryOverlayMessage(u8 *self, u32 *msg) {
    switch (msg[0]) {
    case 1: {
        u8 *textureRect;
        s32 rectWidth;
        *(u32 *)(self + 0x7c) = *(u32 *)msg[1];
        *(void **)(self + 0x80) = UiTexture_FindByName(gPartyMenuEntryTextureName);
        textureRect = UiTexture_GetRect(*(void **)(self + 0x80), 0x24);
        if (textureRect != 0) {
            rectWidth = *(u16 *)(textureRect + 4);
        } else {
            rectWidth = 0;
        }
        *(s16 *)(self + 0x88) = rectWidth >> 1;
        Map_GetViewPosition(self + 0x84, self + 0x86);
        UiObj_SetRect(self, 0, 0, 0x100, 0xc0);
        UiObj_ShowTree(self);
        break;
    }
    case 8:
        Map_GetViewPosition(self + 0x84, self + 0x86);
        break;
    case 0xb: {
        u8 *context = *(u8 **)(self + 0x7c);
        u8 *entry;
        s32 i;
        i = 0;
        goto cond;
        for (;;) {
            entry = ((u8 **)(context + 8))[i];
            if (chk(*(void **)entry)) {
                UiTexture_DrawIndexedRect(*(void **)(self + 0x80), 0x24, 6,
                    (s16)(*(s16 *)(entry + 0x24) - *(s16 *)(self + 0x84) - *(s16 *)(self + 0x88)),
                    (s16)(*(s16 *)(entry + 0x26) - *(s16 *)(self + 0x86) - 0x20),
                    0xa000 - *(s16 *)(entry + 0x28) * 10, 0, 0);
            }
            i++;
cond:
            if (i < *(s8 *)(context + 0x608)) continue;
            break;
        }
        break;
    }
    default:
        return Stub_ReturnZero(self, 0);
    }
    return 0;
}

char gPartyMenuEntryTextureName[12] = "Hensei_4bit";
