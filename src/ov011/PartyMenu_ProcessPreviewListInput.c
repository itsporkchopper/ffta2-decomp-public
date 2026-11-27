#include "types.h"

typedef struct {
    u8 pad0[0x5ec];
    u16 h5ec;
} Rec;

typedef struct {
    u8 pad0[0x7c];
    void *map;
    u8 pad80[4];
    Rec *rec;
    u8 pad88[0x200 - 0x88];
    u16 h200;
    u8 pad202[0x208 - 0x202];
    s32 w208;
    s32 w20c;
} Self;

extern u32 Pad_GetPressed(void);
extern u32 Pad_GetRepeat(void);
extern u32 Pad_GetHeld(void);
extern u32 Touch_GetFlags(void);
extern s32 UiTextPanel_GetTouchStateById(s32);
extern s32 UiList_HandleInput(void *, u32, u32, u32, u32);
extern void UiTextPanel_SetPaletteFlashEnabledById(s32, s32);
extern void Sound_PlayMenuEffect(s32);
extern void UiList_SendIndexedControlEvent(void *, u32);

void PartyMenu_ProcessPreviewListInput(Self *self) {
    u32 b;
    u32 a;
    u32 c;
    u32 d;
    u16 h;
    a = Pad_GetPressed();
    b = Pad_GetRepeat();
    c = Pad_GetHeld();
    d = Touch_GetFlags();
    if (d & 2) {
        if (UiTextPanel_GetTouchStateById(0x49) == 3) {
            a = 0x100;
        } else if (UiTextPanel_GetTouchStateById(0x41) == 3) {
            a = 2;
        } else if (UiTextPanel_GetTouchStateById(0x20) == 3) {
            a = 0x800;
        } else if (UiTextPanel_GetTouchStateById(0x25) == 3) {
            b = 0x100;
        }
    }
    if (UiList_HandleInput(self->map, a, b, c, d) != 0) {
        return;
    }
    if (a & 0x800) {
        UiTextPanel_SetPaletteFlashEnabledById(0x20, 1);
        Sound_PlayMenuEffect(8);
        UiList_SendIndexedControlEvent(self->map, 0x8003);
        return;
    }
    h = self->rec->h5ec;
    if (h == 0xf) {
        if (self->w208 != 0x65) {
            if (self->w208 != 0x60 && self->w208 != 0x61 && self->w208 != 0x62) {
                return;
            }
            if (!(b & 0x300)) {
                return;
            }
            self->h200 = b;
            UiList_SendIndexedControlEvent(self->map, 0x8004);
            return;
        }
    } else {
        if (h != 0xd) {
            return;
        }
        if (self->w20c == -1) {
            return;
        }
    }
    if (a & 0x100) {
        Sound_PlayMenuEffect(8);
        UiList_SendIndexedControlEvent(self->map, 0x8002);
        return;
    }
    if (h != 0xd) {
        return;
    }
    if (!(a & 0x200)) {
        return;
    }
    UiList_SendIndexedControlEvent(self->map, 0x8005);
}
