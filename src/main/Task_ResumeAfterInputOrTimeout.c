#include "types.h"
typedef struct { u8 p[0xc]; void (*f)(u32); } O;
typedef struct { u16 a; u16 b; s32 c; u32 d; } W;
extern u32 Pad_GetPressed(void);
extern u32 Touch_GetFlags(void);
extern s32 Touch_GetPos(u8 *a, u8 *b);
extern s32 HitRects_FindAt(s32 a, u32 b, u32 c, u32 d);
extern void Task_Resume(u32 a);
void Task_ResumeAfterInputOrTimeout(O *o)
{
    W *w = *(W **)((u8 *)o + 8);
    u32 r;
    u16 i = 0;
    u8 x, y;
    goto cond;
body:
    o->f(1);
    r = Pad_GetPressed();
    if (r == 0 && w->c != 0 && (Touch_GetFlags() & 2) && Touch_GetPos(&x, &y) != 0) {
        if (HitRects_FindAt(w->c, x, y, 0x10) >= 0) r = w->b;
    }
    if (r & w->b) goto done;
    i++;
cond:
    if (i < w->a) goto body;
done:
    Task_Resume(w->d);
}
