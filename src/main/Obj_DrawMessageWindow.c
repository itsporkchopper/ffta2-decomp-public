#include "types.h"
typedef struct { u8 b0; } Q;
typedef struct {
    u8 pad0[0x10];
    s16 h10;
    s16 h12;
    u16 h14;
    u8 b16;
    u8 pad17[0x284 - 0x17];
    s32 f284;
    s32 f288;
    u8 pad28c[0x318 - 0x28c];
    Q q;
    u8 pad319[0x35c - 0x319];
    s32 f35c;
    s32 f360;
} O;
extern void Obj_DrawWindowFrame(O *o, int n);
extern void Obj_DrawChoiceIndicators(Q *o, int n);
extern void Obj_DrawBouncingMessageMarker(O *o, s32 a, s32 b);
extern void EventScript_DrawChoiceFaceTexture(s32 a, s32 b, int c);
void Obj_DrawMessageWindow(O *o)
{
    s32 x;
    Q *q = &o->q;
    Obj_DrawWindowFrame(o, 0x2bc);
    if (o->f288 == 7) Obj_DrawChoiceIndicators(q = &o->q, 0x1f4);
    if (o->f284 == 1 && o->f288 == 2 && q->b0 == 0)
        Obj_DrawBouncingMessageMarker(o, o->f360, o->f35c);
    if (o->f360 == 0) return;
    switch (o->f35c) {
    case 0:
    case 2:
        x = o->h10;
        break;
    case 1:
    case 3:
        x = (s16)(o->h10 + o->h14);
        break;
    }
    EventScript_DrawChoiceFaceTexture(x, (s16)(o->h12 + o->b16 - 6), 0x258);
}
