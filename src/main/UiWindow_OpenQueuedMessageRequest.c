#include "types.h"

typedef struct {
    u8 p0[0x78];
    u32 f78_0 : 7;
    u32 f78_7 : 1;
    u32 f78_r : 24;
    u8 p1[0x27];
    u8 fa3;
    s32 fa4;
    u32 fa8_0 : 6;
    u32 fa8_6 : 1;
    u32 fa8_r : 25;
    u16 fac;
    u8 pae[0xa];
    u8 fb8[0x24];
    s32 fdc;
} O;

extern void Msg_CopyRecord(u16 id, void *buf);
extern s32 Obj_CreateMessageWindow(void *a, void *b);
extern void Obj_RequestOpenById(void);
extern void UiObj_ShowTree(void *o);

void UiWindow_OpenQueuedMessageRequest(O *o)
{
    u8 buf[16];
    if (o->fac == 0xffff) {
        return;
    }
    Msg_CopyRecord(o->fac, buf);
    o->fdc = Obj_CreateMessageWindow(o->fb8, buf);
    Obj_RequestOpenById();
    o->fa3 = 1;
    o->fa4 = 0;
    o->fa8_6 = 0;
    if (o != 0) {
        o->f78_7 = 0;
    }
    UiObj_ShowTree(o);
}
