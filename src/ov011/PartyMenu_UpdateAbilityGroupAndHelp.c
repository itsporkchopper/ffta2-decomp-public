#include "types.h"

typedef struct {
    u32 w0;
    u32 w4;
    u32 w8;
} Msg;

typedef struct {
    u32 w0;
    u16 h4;
    u16 h6;
    u32 id : 16;
    u32 rest : 16;
} Item;

typedef struct {
    u8 pad0[0x620];
    s32 f0 : 1;
} Big;

typedef struct {
    u8 pad0[0x84];
    Big *p84;
    u8 pad88[0x218 - 0x88];
    Item *p218;
} Self;

extern void ItemInfo_SetAbilityCategory(u32);
extern void UiTextPanel_SetNormalBrightnessById(s32, s32);
extern s32 HelpWindow_IsClosed(void);
extern void PartyMenu_ProcessHelpWindowRequest(Big *, s32, u32, s32, s32);

void PartyMenu_UpdateAbilityGroupAndHelp(Self *self, Msg *msg) {
    u32 c = (u16)(u16)self->p218[msg->w8].id;
    s32 five = 1;
    ItemInfo_SetAbilityCategory(c);
    UiTextPanel_SetNormalBrightnessById(0x24, c != 0 ? five : 0);
    if (msg->w4 != 0x8003) {
        five = 0;
    }
    if (self->p84->f0) {
        if (HelpWindow_IsClosed() != 0) {
            five = 1;
        }
    }
    PartyMenu_ProcessHelpWindowRequest(self->p84, 0x11, c, five, 0);
}
