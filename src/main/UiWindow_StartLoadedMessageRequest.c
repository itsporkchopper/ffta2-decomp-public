#include "types.h"

typedef struct {
    u8 p0[0x78];
    u32 f78_0 : 7;
    u32 f78_7 : 1;
    u32 f78_r : 24;
    u8 p1[0x27];
    u8 fa3;
    s32 fa4;
    u32 fa8_0 : 4;
    s32 fa8_4 : 1;
    u32 fa8_5 : 1;
    u32 fa8_6 : 1;
    s32 fa8_7 : 1;
    u32 fa8_r : 24;
    void *fac;
    u32 fb0;
    u16 fb4;
    u8 pb6[2];
    u8 fb8[0xc];
    u8 fc4[0x18];
    s32 fdc;
    void *fe0;
} O;

extern void EventMessage_InitBorrowedTextRecord(void *a, u32 b, void *c);
extern void Msg_CopyRecord(u16 id, void *buf);
extern s32 Obj_CreateSideSlidingMessageWindow(void *a, void *b);
extern void Obj_RequestOpenById(void);

void UiWindow_StartLoadedMessageRequest(O *o)
{
    u8 buf[16];
    if (o->fac != 0) {
        EventMessage_InitBorrowedTextRecord(o->fac, o->fb0, buf);
    } else {
        Msg_CopyRecord(o->fb4, buf);
    }
    o->fdc = Obj_CreateSideSlidingMessageWindow(o->fc4, buf);
    Obj_RequestOpenById();
    o->fa3 = 1;
    o->fa4 = 0;
    o->fa8_6 = 0;
}
