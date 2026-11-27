#include "types.h"

typedef struct O {
    u8 pad0[0x10];
    s16 x;
    u8 pad12[0x68c - 0x12];
    u8 b68c;
    u8 pad68d[0x694 - 0x68d];
    s16 h694;
} O;
extern void TextObject_SetArrayX(void *p, s32 a, s32 b);
extern void TextObject_TranslateArray(void *p, s32 a, s32 b, s32 c);
extern void TextObject_SetIdArrayX(void *p, s32 a, s32 b);

void Obj_SnapListWindowToTargetX(O *o, s32 d)
{
    TextObject_SetArrayX((u8 *)o + 0x274, o->b68c, (s16)(o->h694 + 0x10 + d));
    TextObject_TranslateArray((u8 *)o + 0x474, o->b68c, (s16)(o->h694 - o->x), 0);
    TextObject_SetIdArrayX((u8 *)o + 0x674, 1, (s16)(o->h694 + 0xf));
    o->x = o->h694;
}
