#include "types.h"

typedef struct S { u8 pad[0xa8]; u32 pad2 : 9; s32 f : 1; } S;

extern s32 UiWindow_GetRequestObjectId(S *o);
extern void Obj_SetTextSuppressedById(s32 a, u32 b);

void UiWindow_SetRequestTextEnabled(S *o, s32 flag)
{
    u32 r4;
    s32 r;
    if (o == 0) return;
    r4 = flag == 0;
    if (o->f == r4) return;
    o->f = r4;
    r = UiWindow_GetRequestObjectId(o);
    if (r == -1) return;
    Obj_SetTextSuppressedById(r, r4);
}
