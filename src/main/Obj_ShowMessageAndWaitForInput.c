#include "types.h"

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fc;
    s16 f10;
    s16 f12;
    u8 f14;
    u8 f15;
    s32 f18;
    s32 f1c;
    u32 b0 : 1;
    u32 b1 : 1;
    u32 b2 : 1;
    u32 b3 : 1;
} St;

extern void Msg_CopyRecord(u32, void *);
extern void MI_CpuFill8(void *, s32, s32);
extern s32 Obj_CreateMessageWindow(St *, void *);
extern void Obj_RequestOpenById(void);
extern s32 Obj_GetStateById(s32);
extern void Pad_ClearPressed(void);
extern s32 Pad_GetPressed(void);
extern u32 Touch_GetFlags(void);
extern s32 Touch_GetPos(u8 *, u8 *);
extern void Obj_CloseAndDestroy(u8 *, s32 *, s32);

typedef struct {
    u8 pr[2];
    u8 pad[2];
    s32 h;
    St st;
    u8 buf[16];
} W;

void Obj_ShowMessageAndWaitForInput(u8 *o, s32 id, s16 v)
{
    W w;
    s32 r;

    Msg_CopyRecord((u16)id, w.buf);
    MI_CpuFill8(&w.st, 0, 0x24);
    w.st.f0 = 1;
    w.st.b3 = 1;
    w.st.fc = 0;
    w.st.f10 = 0x7fff;
    w.st.f12 = v;
    w.st.fc = 0;
    w.st.b0 = 1;
    w.st.b1 = 0;
    w.st.f1c = 1;
    w.st.f4 = 0;
    w.st.f0 = 1;
    w.st.f14 = 0;
    w.st.f15 = 0;
    w.st.f18 = 0;
    w.st.f8 = 1;
    w.h = Obj_CreateMessageWindow(&w.st, w.buf);
    Obj_RequestOpenById();
    for (;;) {
        if (Obj_GetStateById(w.h) == 2) break;
        (*(void (**)(s32))(o + 0xc))(1);
    }
    Pad_ClearPressed();
    for (;;) {
        r = Pad_GetPressed();
        if ((Touch_GetFlags() & 2) != 0) {
            if (Touch_GetPos(&w.pr[1], &w.pr[0]) != 0) r = 1;
        }
        if ((r & 3) != 0) break;
        (*(void (**)(s32))(o + 0xc))(1);
    }
    Obj_CloseAndDestroy(o, &w.h, 0);
}
