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
    u32 lo : 8;
    u32 mid : 7;
    u32 f15 : 1;
} Self;

extern s32 HelpWindow_IsReady(void);
extern void HelpWindow_RequestClose(void);
extern void MapCursor_SetSuspended(s32);
extern void MapCursor_SetMode(s32);
extern s32 PartyMenu_CreateMessageWindow(s32, s32, s32, u8, s32);
extern void UiObj_SetHitTestEnabled(void *, s32);

void PartyMenu_OpenConfiguredMessageWindow(Self *self) {
    if (HelpWindow_IsReady() != 0) {
        HelpWindow_RequestClose();
        self->b1fc = 6;
    }
    MapCursor_SetSuspended(1);
    MapCursor_SetMode(4);
    self->f15 = 1;
    self->lo = 4;
    self->w1f4 = PartyMenu_CreateMessageWindow(self->h212, 0, 0, self->lo, 0);
    UiObj_SetHitTestEnabled(self->o, 0);
}
