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
extern void Msg_CopyRecord(u32, void *);
extern void MI_CpuFill8(void *, int, int);
extern int Obj_CreateMessageWindow(C *, void *);
extern void Obj_RequestOpenById(int);
extern int Obj_GetStateById(int);
extern int Obj_GetChoiceIndexById(int);
extern int func_02053d0c(int);
extern void Obj_CloseAndDestroy(O *, int *, int);

int Auction_ShowChoiceMessage(O *o, u32 id, u32 val)
{
    int h;
    u8 buf[16];
    C c;
    int r;
    Msg_CopyRecord((u16)id, buf);
    MI_CpuFill8(&c, 0, 0x24);
    c.w7 = 1;
    c.fl |= 8;
    c.w3 = 0;
    c.w7 = 1;
    c.h4 = 0x8000 - 1;
    c.fl &= ~1;
    c.fl &= ~2;
    c.fl |= 0x10;
    c.h5 = val;
    c.fl &= ~0x40;
    c.w1 = 0;
    c.w0 = 1;
    c.w6 = 0;
    c.w2 = 1;
    h = Obj_CreateMessageWindow(&c, buf);
    Obj_RequestOpenById(h);
    for (;;) {
        if (Obj_GetStateById(h) == 7) break;
        o->fn(1);
    }
    r = Obj_GetChoiceIndexById(h);
    r = (r != func_02053d0c(h)) ? 1 : 0;
    Obj_CloseAndDestroy(o, &h, 1);
    return r;
}
