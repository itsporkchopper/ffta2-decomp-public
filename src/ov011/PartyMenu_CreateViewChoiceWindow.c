#pragma opt_lifetimes off
#include "types.h"

typedef struct {
    u8 cnt;
    u8 pad[3];
    u32 w[256];
    u32 padw;
    u16 h[256];
} ListB;

typedef struct {
    u32 u0;
    u32 u4;
    u32 u8;
    u32 uc;
    u32 u10;
    u16 u14;
    s16 u16_;
    u8 u18;
    u8 u19;
    u8 u1a;
    u8 u1b;
    u32 u1c;
    u32 u20;
    u32 u24;
    u8 pad28[0x10];
    u8 u38;
    u8 pad39[0xf];
    u32 u48;
} ListA;

extern void MI_CpuFill8(void *, s32, s32);
extern u32 Msg_GetString(u16, s32, s32);
extern s32 func_020e0ea0(void);
extern s32 func_0208ac10(void);
extern void *func_02055ab0(void *, void *);
extern void PartyMenu_UpdateTextPanel(void *);

void PartyMenu_CreateViewChoiceWindow(u8 *self) {
    ListA a;
    ListB *b = (ListB *)(self + 0xd4);
    s32 n = 0;
    s32 id;
    MI_CpuFill8(&a, 0, 0x4c);
    a.u20 = 0;
    a.u24 = 0;
    MI_CpuFill8(b, 0, 0x510);
    a.u4 = 1;
    a.u8 = 1;
    a.uc = 3;
    a.u1b = 0;
    a.u20 = 3;
    a.u38 = 0x48;
    a.u48 |= 0xc;
    switch (func_0208ac10()) {
    case 0:
    case 4:
        b->w[0] = Msg_GetString(0x237e, 0, 0);
        b->h[0] = 3;
        b->w[1] = Msg_GetString(0x237f, 0, 0);
        b->h[1] = 5;
        b->w[2] = Msg_GetString(0x2380, 0, 0);
        b->h[2] = 6;
        b->w[3] = Msg_GetString(0x2381, 0, 0);
        b->h[3] = 7;
        n = 4;
        if (func_0208ac10() == 0) {
            b->w[4] = Msg_GetString(0x2382, 0, 0);
            b->h[4] = 8;
            n = 5;
        }
        PartyMenu_UpdateTextPanel(self);
        break;
    case 1:
        b->w[0] = Msg_GetString(0x23b5, 0, 0);
        b->h[0] = 10;
        b->w[1] = Msg_GetString(0x237c, 0, 0);
        b->h[1] = 2;
        b->w[2] = Msg_GetString(0x237d, 0, 0);
        b->h[2] = 4;
        b->w[3] = Msg_GetString(0x23b6, 0, 0);
        b->h[3] = 11;
        n = 4;
        break;
    case 2:
        b->w[0] = Msg_GetString(0x2382, 0, 0);
        b->h[0] = 12;
        b->w[1] = Msg_GetString(0x237c, 0, 0);
        b->h[1] = 2;
        b->w[2] = Msg_GetString(0x237d, 0, 0);
        b->h[2] = 4;
        b->w[3] = Msg_GetString(0x23b6, 0, 0);
        b->h[3] = 11;
        n = 4;
        break;
    case 3:
        b->w[0] = Msg_GetString(0x237c, 0, 0);
        b->h[0] = 2;
        b->w[1] = Msg_GetString(0x237d, 0, 0);
        b->h[1] = 4;
        b->w[2] = Msg_GetString(0x2383, 0, 0);
        b->h[2] = 9;
        n = 3;
        break;
    }
    a.u14 = 0;
    a.u16_ = func_020e0ea0() - 0xc4;
    id = 0;
    goto c2;
l2:
    if (*(u16 *)(self + 0x5ee) == b->h[id]) {
        a.u1b = id;
        goto done;
    }
    id++;
c2:
    if (id < n) goto l2;
done:
    b->cnt = n;
    a.u1a = b->cnt;
    func_02055ab0(&a, b);
}
