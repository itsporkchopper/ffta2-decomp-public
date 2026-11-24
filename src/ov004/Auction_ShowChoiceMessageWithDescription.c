#include "types.h"

typedef struct {
    u32 w0, w1, w2, w3;
    u16 h4, h5;
    u8 b6, b7;
    u16 pad;
    u32 w6, w7;
    u32 fl;
} C;
typedef struct { u32 pad[3]; void (*fn)(int); } O;
typedef struct { u8 pad[0xa1]; u8 lo : 4; u8 f4 : 1; } Q;

extern const u16 gAuctionChoiceDescriptionMessageIds[2];
extern int Pad_GetPressed(void);
extern int Touch_GetFlags(void);
extern int Touch_GetPos(u8 *, u8 *);
extern Q *func_020e89a0(void);
extern void Msg_CopyRecord(u16, void *);
extern void MI_CpuFill8(void *, int, int);
extern int Obj_CreateMessageWindow(C *, void *);
extern void Obj_RequestOpenById(int);
extern int func_02053d0c(int);
extern int Obj_GetChoiceIndexById(int);
extern void func_02053e70(int, int, int);
extern int Obj_GetStateById(int);
extern void Obj_RequestCloseById(int);
extern void func_0205384c(int);
extern void func_02053788(int, void *);
extern void Obj_DestroyById(int *);

int Auction_ShowChoiceMessageWithDescription(O *o, u32 id, int val)
{
    u8 buf[16];
    C c;
    int h1;
    int h2;
    u16 arr[2];
    u8 pa, pb;
    int result;
    int retry;
    int r4, r8, r9, r7, st;
    Q *q;

    h1 = -1;
    h2 = -1;
    arr[0] = gAuctionChoiceDescriptionMessageIds[0];
    arr[1] = gAuctionChoiceDescriptionMessageIds[1];
    do {
    for (;;) {
        r4 = Pad_GetPressed();
        if (Touch_GetFlags() & 2) {
            if (Touch_GetPos(&pa, &pb) != 0) r4 = 1;
        }
        if (r4 & 1) break;
        o->fn(1);
    }
    retry = 0;
    q = func_020e89a0();
    Msg_CopyRecord(id, buf);
    MI_CpuFill8(&c, 0, 0x24);
    c.fl |= 8;
    c.fl &= ~1;
    c.fl &= ~2;
    c.fl &= ~0x40;
    c.w7 = 1;
    c.h4 = 0x7fff;
    c.w3 = 0;
    c.w1 = 0;
    c.w6 = 0;
    c.h5 = val;
    c.w0 = 1;
    c.w2 = 1;
    h1 = Obj_CreateMessageWindow(&c, buf);
    Obj_RequestOpenById(h1);
    r8 = func_02053d0c(h1);
    r9 = Obj_GetChoiceIndexById(h1);
    if (!q->f4) {
        func_02053e70(h1, (r8 ^ 1) & 0xff, 1);
    }
    Msg_CopyRecord(arr[func_02053d0c(h1)], buf);
    MI_CpuFill8(&c, 0, 0x24);
    c.w7 = 1;
    c.w2 = 1;
    c.h4 = 0x7fff;
    c.w3 = 0;
    c.w6 = 0;
    c.w1 = 0;
    c.w0 = 0;
    c.fl |= 8;
    c.h5 = val + 0x54;
    c.fl &= ~1;
    c.fl |= 3;
    c.fl &= ~0x40;
    c.fl |= 0x400;
    c.b6 = 0xfc;
    c.b7 = 0x38;
    h2 = Obj_CreateMessageWindow(&c, buf);
    Obj_RequestOpenById(h2);
    result = 1;
    for (;;) {
        if (Obj_GetStateById(h1) == 3 && Obj_GetStateById(h2) == 3) break;
        o->fn(1);
    }
    for (;;) {
        r7 = Obj_GetChoiceIndexById(h1);
        st = Obj_GetStateById(h1);
        if (st == 7) {
            if (r7 == r8) result = 0;
            else result = 1;
            Obj_RequestCloseById(h2);
            break;
        } else if (st == 9) {
            retry = 1;
            Obj_RequestCloseById(h2);
            break;
        } else if (r7 != r9 && (u32)(st - 10) <= 1) {
            r9 = r7;
            func_0205384c(h2);
            Msg_CopyRecord(arr[r7], buf);
            func_02053788(h2, buf);
        }
        o->fn(1);
    }
    for (;;) {
        if (Obj_GetStateById(h1) == 5 && Obj_GetStateById(h2) == 5) break;
        o->fn(1);
    }
    Obj_DestroyById(&h1);
    Obj_DestroyById(&h2);
    } while (retry != 0);
    return result;
}
