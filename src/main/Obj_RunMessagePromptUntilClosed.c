#include "types.h"
typedef struct { u8 p[0xc]; void (*f)(u32); } O;
typedef struct {
    u32 f0; u32 f4; u32 f8; u32 fc;
    s16 f10; s16 f12; u32 f14; u32 f18; u32 f1c;
    u32 b0 : 1; u32 b1 : 2; u32 b3 : 1; u32 b4 : 1; u32 b5 : 1;
} A;
extern u32 Msg_ContainsChoiceControl(u16 a);
extern void Msg_CopyRecord(u16 a, void *b);
extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern u32 Obj_CreateMessageWindow(A *a, void *b);
extern void Obj_RequestOpenById(u32 h);
extern u32 Obj_GetStateById(u32 h);
extern void Sound_PlayMenuCue(s32 a);
extern u32 Obj_GetChoiceIndexById(u32 h);
extern void Obj_DestroyById(u32 *h);
u32 Obj_RunMessagePromptUntilClosed(u32 a, s32 b, s32 c, O *o)
{
    u8 B[0x10];
    A x;
    u32 h;
    u32 r;
    u32 run;
    Msg_ContainsChoiceControl((u16)a);
    Msg_CopyRecord((u16)a, B);
    MI_CpuFill8(&x, 0, 0x24);
    x.f18 = 0;
    x.f1c = 1;
    x.f4 = 0;
    x.b3 = 1;
    x.f10 = 0x7fff;
    x.f0 = 1;
    x.fc = 0;
    x.f12 = 0x40;
    x.b3 = 0;
    x.f8 = 1;
    x.b5 = 1;
    x.b0 = (b >= 0);
    if (c != 0) x.f18 = 0;
    h = Obj_CreateMessageWindow(&x, B);
    Obj_RequestOpenById(h);
    do { o->f(1); } while (Obj_GetStateById(h) != 3);
    r = 1;
    Sound_PlayMenuCue(b);
    run = r;
    for (;;) {
        o->f(1);
        switch (Obj_GetStateById(h)) {
        case 7: r = Obj_GetChoiceIndexById(h); break;
        case 9: r = 0xfe; break;
        case 5: Obj_DestroyById(&h); break;
        case 6: run = 0; break;
        default: break;
        }
        if (run == 0) break;
    }
    o->f(1);
    return r;
}
