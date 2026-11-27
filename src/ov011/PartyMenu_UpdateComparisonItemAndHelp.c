#include "types.h"

typedef struct {
    u8 pad0[0x620];
    s32 f0 : 1;
} Q;

typedef struct {
    u8 pad0[0x8c];
    u16 h8c;
    u16 h8e;
    u8 pad90[0x94 - 0x90];
} E;

typedef struct {
    u8 pad0[0x84];
    Q *q;
    u8 pad88[0x5ec - 0x88];
    u16 hec;
} Qx;

typedef struct {
    u8 pad0[0x84];
    Qx *q;
    u8 pad88[0x218 - 0x88];
    E *e218;
} Self;

extern void *PartyMenu_GetSelectedEntry(Self *);
extern void ItemInfo_SetComparisonItem(u16);
extern void UiTextPanel_SetNormalBrightnessById(s32, s32);
extern s32 HelpWindow_IsClosed(void);
extern s32 PartyMenu_ProcessHelpWindowRequest(void *, u16, s32, s32, s32);

s32 PartyMenu_UpdateComparisonItemAndHelp(Self *self, u32 *msg) {
    E *e;
    s32 flag;
    PartyMenu_GetSelectedEntry(self);
    e = &self->e218[msg[2]];
    flag = 1;
    ItemInfo_SetComparisonItem(e->h8c);
    if (self->q->hec == 3 || self->q->hec == 0x14) {
        s32 b = 1;
        if (e->h8c == 0) {
            b = 0;
        }
        UiTextPanel_SetNormalBrightnessById(0x22, b);
    }
    if (msg[1] != 0x8003) {
        flag = 0;
    }
    if (((Q *)self->q)->f0) {
        if (HelpWindow_IsClosed() != 0) {
            flag = 1;
        }
    }
    return PartyMenu_ProcessHelpWindowRequest(self->q, e->h8e, 0, flag, 0);
}
