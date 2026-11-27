#include "types.h"

typedef struct T { u8 pad[0xc]; void (*f0c)(u32); } T;
typedef struct S {
    u32 f0; u32 f4; u32 f8; u32 fc; u16 h10; u16 h12; u32 f14; u32 f18; u32 f1c;
    u32 b0 : 1; u32 b1 : 1; u32 b2 : 1; u32 b3 : 1; u32 b4 : 1; u32 b5 : 1; u32 b6 : 1; u32 rest : 25;
} S;
typedef struct T2 { u32 w[4]; } T2;

extern void Msg_CopyRecord(u16 a, T2 *o);
extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern u32 Obj_CreateMessageWindow(S *s, T2 *t);
extern void Obj_RequestOpenById(void);
extern u32 Obj_GetStateById(u32 h);
extern void Obj_RequestCloseById(u32 h);
extern u32 Pad_GetPressed(void);
extern u32 Touch_GetFlags(void);
extern s32 Touch_GetPos(u8 *a, u8 *b);
extern void Touch_ClearFlags(void);
extern void Obj_CloseAndDestroy(T *t, u32 *h, u32 f);

void Obj_ShowMessageAndWaitForClose(T *t, u32 a, u32 b, u32 c, s32 d, u32 e, u32 f)
{
    T2 t2;
    S s;
    u32 h;
    u8 b1;
    u8 b0;
    u32 q;
    u32 w;
    if (d > 0) {
        t->f0c(d);
    }
    Msg_CopyRecord(a, &t2);
    MI_CpuFill8(&s, 0, 0x24);
    s.f1c = 1;
    s.fc = 0;
    s.f18 = 0;
    s.f4 = 0;
    s.h10 = 0x7fff;
    s.b3 = 1;
    s.b0 = 0;
    s.b1 = 0;
    s.b6 = c;
    s.f0 = 1;
    s.f8 = 1;
    s.h12 = b;
    q = f & 1;
    if (q) {
        s.b3 = 0;
        s.b5 = 1;
    }
    if (e != 0) s.f18 = e;
    h = Obj_CreateMessageWindow(&s, &t2);
    Obj_RequestOpenById();
    if (q == 0) {
        for (;;) {
            if (Obj_GetStateById(h) == 2) break;
            t->f0c(1);
        }
        for (;;) {
            u32 r10 = Pad_GetPressed();
            u32 r9 = Touch_GetFlags();
            if (Touch_GetPos(&b1, &b0) != 0 && (r9 & 2)) {
                r10 = 1;
                Touch_ClearFlags();
            }
            if ((r10 & 3) != 0) break;
            t->f0c(1);
        }
        Obj_RequestCloseById(h);
    }
    Obj_CloseAndDestroy(t, &h, 1);
}
