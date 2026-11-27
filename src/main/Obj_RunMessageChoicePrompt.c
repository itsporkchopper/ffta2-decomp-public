#include "types.h"

typedef struct T { u8 pad[0xc]; void (*f0c)(u32); } T;
typedef struct S {
    u32 f0; u32 f4; u32 f8; u32 fc; u16 h10; u16 h12; u32 f14; u32 f18; u32 f1c;
    u32 b0 : 1; u32 b1 : 1; u32 b2 : 1; u32 b3 : 1; u32 rest : 28;
} S;
typedef struct T2 { u32 w[4]; } T2;

extern void Msg_CopyRecord(u16 a, T2 *o);
extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern u32 Obj_CreateMessageWindow(S *s, T2 *t);
extern void Obj_RequestOpenById(void);
extern u32 Obj_GetStateById(u32 h);
extern u32 Obj_GetChoiceIndexById(u32 h);
extern void Obj_RequestCloseById(u32 h);
extern void Sound_PlayMenuEffect(u32 a);
extern void Obj_DestroyById(u32 *h);

s32 Obj_RunMessageChoicePrompt(T *t, u16 a)
{
    T2 t2;
    S s;
    u32 h;
    s32 r = 0;
    s32 run = 1;
    MI_CpuFill8(&t2, 0, 0x10);
    Msg_CopyRecord(a, &t2);
    MI_CpuFill8(&s, 0, 0x24);
    s.f1c = 1;
    s.h10 = 0x7fff;
    s.f0 = 1;
    s.b1 = 1;
    s.b3 = 1;
    s.b0 = 1;
    s.f8 = 1;
    s.f4 = 0;
    s.fc = 0;
    s.f18 = 0;
    s.h12 = 0x20;
    h = Obj_CreateMessageWindow(&s, &t2);
    Obj_RequestOpenById();
    goto cond;
body:
    {
        switch (Obj_GetStateById(h)) {
        case 7:
            r = Obj_GetChoiceIndexById(h);
            Obj_RequestCloseById(h);
            break;
        case 9:
            r = 2;
            Obj_RequestCloseById(h);
            break;
        case 2:
            Sound_PlayMenuEffect(0xb);
            break;
        case 5:
            Obj_DestroyById(&h);
            break;
        case 6:
            if (r != 0) return r;
            run = 0;
            break;
        }
        t->f0c(1);
    }
cond:
    if (run != 0) goto body;
    return 0;
}
