#include "types.h"
typedef struct { u8 p[0xc]; void (*f)(u32); } O;
typedef struct {
    u32 f0; u32 f4; u32 f8; u32 fc;
    s16 f10; s16 f12; u32 f14; u32 f18; u32 f1c;
    u32 b0 : 1; u32 b1 : 2; u32 b3 : 1; u32 b4 : 1; u32 b5 : 1;
} A;
extern u32 Text_GetPrimaryArgument(void);
extern s32 Text_LoadInlineItemIcon(u16 a, u32 b);
extern u32 Msg_ContainsChoiceControl(u16 a);
extern void Msg_CopyRecord(u16 a, void *b);
extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern u32 Obj_CreateMessageWindow(A *a, void *b);
extern void Obj_RequestOpenById(u32 h);
extern u32 Obj_GetStateById(u32 h);
extern void Sound_PlayMenuCue(s32 a);
extern u32 Obj_GetChoiceIndexById(u32 h);
extern void Obj_DestroyById(u32 *h);
extern void Obj_RequestCloseById(u32 h);
extern u32 Pad_GetPressed(void);
extern u32 Touch_GetFlags(void);
extern void Text_ReleaseInlineItemIconResources(u32 a);
u32 Obj_RunDismissibleMessagePrompt(u32 a, s32 b, O *o)
{
    u8 B[0x10];
    A x;
    u32 h;
    u32 r;
    u32 k, w, s, t;
    if (a == 0x9098 || a == 0x90ce || a == 0x90e7) {
        goto c1;
    l1: o->f(1);
    c1: if (Text_LoadInlineItemIcon((u16)Text_GetPrimaryArgument(), 0) == 0) goto l1;
        k = 1;
    } else {
        k = 0;
    }
    w = Msg_ContainsChoiceControl((u16)a);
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
    x.f8 = 1;
    x.b0 = (b >= 0);
    h = Obj_CreateMessageWindow(&x, B);
    Obj_RequestOpenById(h);
    do { o->f(1); } while (Obj_GetStateById(h) != 3);
    Sound_PlayMenuCue(b);
    r = 1;
    for (;;) {
        o->f(1);
        s = Obj_GetStateById(h);
        if (w == 0) {
            t = Pad_GetPressed();
            if (Touch_GetFlags() & 2) t = 1;
        } else {
            t = 0;
        }
        if ((t & 3) != 0 || s == 9 || s == 7) break;
    }
    if (s == 7) {
        r = Obj_GetChoiceIndexById(h);
    } else if (s == 9) {
        r = 0xfe;
    } else {
        r = 0xff;
        Obj_RequestCloseById(h);
    }
    do { o->f(1); } while (Obj_GetStateById(h) != 5);
    o->f(1);
    Obj_DestroyById(&h);
    o->f(1);
    if (k != 0) Text_ReleaseInlineItemIconResources(0);
    return r;
}
