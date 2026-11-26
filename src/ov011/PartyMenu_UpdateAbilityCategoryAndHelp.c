#include "types.h"

typedef struct {
    u8 pad0[0x5ec];
    u16 hec;
    u8 pad5ee[0x620 - 0x5ee];
    s32 f0 : 1;
} Q;

typedef struct {
    u8 pad0[0x8c];
    u16 h8c;
    u16 h8e;
} E;

typedef struct {
    u8 pad0[0x9e];
    s16 h9e;
    s16 ha0;
    s16 ha2;
    s16 ha4;
    s16 ha6;
    s16 ha8;
} O;

typedef struct {
    u8 pad0[0x7c];
    O *o;
    u8 pad80[0x84 - 0x80];
    Q *q;
    u8 pad88[0x218 - 0x88];
    u8 *e218;
} Self;

extern void ItemInfo_SetAbilityCategory(u16);
extern void UiTextPanel_SetNormalBrightnessById(s32, s32);
extern s32 HelpWindow_IsClosed(void);
extern s32 func_ov011_0213dcd8(void *, u16, s32, s32, s32);

s32 PartyMenu_UpdateAbilityCategoryAndHelp(Self *self, u32 *msg) {
    s32 t;
    E *e;
    u16 h;
    s32 flag;
    if (self->o == 0) {
        t = 0;
    } else {
        t = self->o->ha8 + self->o->ha2 + self->o->h9e * (self->o->ha6 + self->o->ha4);
    }
    e = (E *)(self->e218 + t * 0x94);
    h = e->h8e;
    flag = 1;
    ItemInfo_SetAbilityCategory(h);
    if (self->q->hec == 5) {
        s32 b = flag;
        if (e->h8c == 0) {
            b = 0;
        }
        if (h == 0x60 || h == 0x62) {
            b = 0;
        }
        UiTextPanel_SetNormalBrightnessById(0x22, b);
    }
    if (msg[1] != 0x8003) {
        flag = 0;
    }
    if (self->q->f0) {
        if (HelpWindow_IsClosed() != 0) {
            flag = 1;
        }
    }
    return func_ov011_0213dcd8(self->q, h, 0, flag, 0);
}
