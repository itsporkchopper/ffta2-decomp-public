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
extern void *func_02055ab0(void *, void *);
extern void Obj_RequestOpenById(void);
extern void Obj_SetCurrentById(void *);

s32 PartyMenu_CreateSelectionWindow(u8 *self) {
    ListA a;
    ListB *b = (ListB *)(self + 0x88);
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
    a.u20 = 4;
    a.u48 |= 4;
    a.u38 = 0x48;
    id = 0x23a7;
    goto c1;
l1:
    b->w[n] = Msg_GetString(id, 0, 0);
    b->h[n] = id - 0x23a6;
    n++;
    id++;
c1:
    if (id <= 0x23b4) goto l1;
    a.u14 = 0;
    a.u16_ = func_020e0ea0() - 0xc4;
    b->cnt = n;
    a.u1a = (n > 8) ? 8 : n;
    a.u1b = id = 0;
    goto c2;
l2:
    if (*(u16 *)(self + 0x59a) == b->h[id]) {
        a.u1b = id;
        goto done;
    }
    id++;
c2:
    if (id < n) goto l2;
done:
    *(void **)(self + 0x80) = func_02055ab0(&a, b);
    Obj_RequestOpenById();
    Obj_SetCurrentById(*(void **)(self + 0x80));
    return 1;
}
