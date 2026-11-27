#include "types.h"

typedef struct {
    u32 w0;
    u16 h4;
    u16 h6;
    s8 b8;
    s8 b9;
    s8 ba;
    s8 bb;
    u32 wc;
} Item;

typedef struct {
    u32 w0;
    u32 w4;
    u32 w8;
} Msg;

typedef struct {
    u8 pad0[0x9e];
    s16 h9e;
    u8 pad9f[0xa2 - 0xa0];
    s16 ha2;
    s16 ha4;
    s16 ha6;
    s16 ha8;
} Cur;

typedef struct {
    u8 pad0[0x620];
    s32 f0 : 1;
} Big;

typedef struct {
    u8 pad0[0x7c];
    Cur *o;
    u8 pad80[4];
    Big *p84;
    u8 pad88[0x218 - 0x88];
    Item *p218;
} Self;

typedef struct {
    u8 pad0[8];
    s16 h8;
    s16 ha;
    s16 hc;
    u8 pade[2];
} Buf;

extern void MI_CpuFill8(void *, s32, s32);
extern void ItemInfo_SetComparisonStats(void *);
extern s32 HelpWindow_IsClosed(void);
extern void PartyMenu_ProcessHelpWindowRequest(Big *, s32, void *, s32, s32);

void PartyMenu_UpdateComparisonStatsAndHelp(Self *self, Msg *msg) {
    Cur *o = self->o;
    Item *it;
    s32 idx;
    s32 five;
    Buf buf;
    if (o == 0) {
        idx = 0;
    } else {
        idx = o->h9e * (o->ha6 + o->ha4) + (o->ha8 + o->ha2);
    }
    it = self->p218 + idx;
    five = 1;
    MI_CpuFill8(&buf, 0, 0x10);
    buf.h8 = it->b8;
    buf.ha = it->b9;
    buf.hc = it->ba;
    ItemInfo_SetComparisonStats(&buf);
    if (msg->w4 != 0x8003) {
        five = 0;
    }
    if (self->p84->f0) {
        if (HelpWindow_IsClosed() != 0) {
            five = 1;
        }
    }
    PartyMenu_ProcessHelpWindowRequest(self->p84, 6, it, five, 0);
}
