#include "types.h"

typedef struct T { u8 pad[0xc]; void (*f0c)(u32); } T;
typedef struct S {
    u32 f0; u32 f4; u32 f8; u32 fc; u16 h10; u16 h12; u32 f14; u32 f18; u32 f1c;
    u32 b0 : 1; u32 b1 : 1; u32 b2 : 1; u32 b3 : 1; u32 b4 : 2; u32 b6 : 1; u32 rest : 25;
} S;
typedef struct T2 { u32 w[4]; } T2;

extern void Msg_CopyRecord(u16 a, T2 *o);
extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern u32 Obj_CreateMessageWindow(S *s, T2 *t);
extern void Obj_RequestOpenById(void);
extern u32 Obj_GetStateById(u32 h);
extern u32 Obj_GetChoiceIndexById(u32 h);
extern u32 Obj_GetWindowChoiceIndexById(u32 h);
extern void Obj_CloseAndDestroy(T *t, u32 *h, u32 f);

BOOL Obj_RunMessagePromptAndCompareChoice(T *t, u32 a, s32 b, s32 c, u32 d, u32 e)
{
    T2 t2;
    S s;
    u32 h;
    BOOL r;
    Msg_CopyRecord(a, &t2);
    MI_CpuFill8(&s, 0, 0x24);
    s.f8 = 0;
    s.b3 = 1;
    s.f1c = 1;
    s.fc = 0;
    s.f18 = 0;
    s.h10 = 0x7fff;
    s.f0 = 1;
    s.f4 = 0;
    s.h12 = b;
    s.b0 = (e & 1) != 0;
    s.f18 = 0;
    s.f8 = 1;
    s.b1 = 0;
    s.b6 = d;
    if (c != 0) s.fc = 1;
    h = Obj_CreateMessageWindow(&s, &t2);
    Obj_RequestOpenById();
    r = 1;
    for (;;) {
        if (Obj_GetStateById(h) == 7) {
            r = Obj_GetChoiceIndexById(h);
            if (r == Obj_GetWindowChoiceIndexById(h)) r = 0; else r = 1;
            break;
        }
        if (Obj_GetStateById(h) == 9) {
            r = 1;
            break;
        }
        t->f0c(r);
    }
    Obj_CloseAndDestroy(t, &h, 1);
    return r;
}
