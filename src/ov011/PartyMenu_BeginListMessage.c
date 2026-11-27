#include "types.h"

typedef struct {
    u8 pad0[0x7c];
    void *o;
    u8 pad80[0x1f4 - 0x80];
    s32 w1f4;
    u8 b1f8[4];
    u8 b1fc;
    u8 pad1fd[0x212 - 0x1fd];
    u16 h212;
    u8 pad214[0x21c - 0x214];
    u32 fl;
} Self;

extern s32 HelpWindow_IsReady(void);
extern void HelpWindow_RequestClose(void);
extern void Sound_PlayMenuEffect(s32);
extern void MapCursor_SetSuspended(s32);
extern void MapCursor_SetMode(s32);
extern s32 PartyMenu_CreateMessageWindow(s32, void *, s32, s32, s32);
extern void UiObj_SetHitTestEnabled(void *, s32);

void PartyMenu_BeginListMessage(Self *self) {
    if (HelpWindow_IsReady() != 0) {
        HelpWindow_RequestClose();
        self->b1fc = 6;
    }
    Sound_PlayMenuEffect(0xb);
    MapCursor_SetSuspended(1);
    MapCursor_SetMode(4);
    self->fl |= 0x4000;
    self->w1f4 = PartyMenu_CreateMessageWindow(self->h212, self->b1f8, 1, 0, 0);
    UiObj_SetHitTestEnabled(self->o, 0);
}
