#include "types.h"

typedef struct {
    s16 h0;
    s16 h2;
    u32 w[32];
} Tab;

typedef struct {
    u8 pad0[0x9e];
    s16 h9e;
} Rec;

typedef struct {
    u8 pad0[0x24];
    u8 x24[0x7c - 0x24];
    Rec *rec;
    u8 pad80[0x200 - 0x80];
    u16 h200;
    u8 pad202[0x218 - 0x202];
    Tab *tab;
} Self;

extern void Sound_PlayMenuEffect(s32);
extern u32 PartyMenu_BuildAbilityRows(Self *, u8, u16 *, s32 *);
extern void *UiElement_FindById(void *, s32);
extern u32 Msg_GetString(u16, s32, s32);
extern void UiText_SetString(void *, u32, s32);
extern void UiList_ConfigureGrid(void *, s32, s16, s32);
extern void UiList_SetScrollAndSelection(void *, s32, s32, s32);

void PartyMenu_CycleDisplayedAbilityGroup(Self *self) {
    Tab *tab = self->tab;
    u16 out = 0;
    u32 n;
    void *o;
    if (tab->h2 <= 1) {
        Sound_PlayMenuEffect(0xa);
        return;
    }
    if (self->h200 & 0x100) {
        tab->h0 = tab->h0 + 1;
        if (tab->h0 > tab->h2 - 1) {
            tab->h0 = 0;
        }
    } else if (self->h200 & 0x200) {
        tab->h0 = tab->h0 - 1;
        if (tab->h0 < 0) {
            tab->h0 = tab->h2 - 1;
        }
    }
    n = PartyMenu_BuildAbilityRows(self, tab->w[tab->h0], &out, 0);
    o = UiElement_FindById(self->x24, 0x15);
    UiText_SetString(o, Msg_GetString(out, 0, 0), 0);
    UiList_ConfigureGrid(self->rec, self->rec->h9e, (u16)n, 0);
    UiList_SetScrollAndSelection(self->rec, 0, 0, 1);
    Sound_PlayMenuEffect(8);
}
