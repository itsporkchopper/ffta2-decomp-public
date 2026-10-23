#include "types.h"
typedef struct { u8 p[0xc]; void (*f)(u32); } O;
typedef struct { u16 a; u16 b; s32 c; u32 d; } W;
extern u32 func_0201ead8(void);
extern u32 func_020ca450(void);
extern s32 func_020ca3f8(u8 *a, u8 *b);
extern s32 func_020ca7b4(s32 a, u32 b, u32 c, u32 d);
extern void func_0201dd54(u32 a);
void func_02049464(O *o)
{
    W *w = *(W **)((u8 *)o + 8);
    u32 r;
    u16 i = 0;
    u8 x, y;
    goto cond;
body:
    o->f(1);
    r = func_0201ead8();
    if (r == 0 && w->c != 0 && (func_020ca450() & 2) && func_020ca3f8(&x, &y) != 0) {
        if (func_020ca7b4(w->c, x, y, 0x10) >= 0) r = w->b;
    }
    if (r & w->b) goto done;
    i++;
cond:
    if (i < w->a) goto body;
done:
    func_0201dd54(w->d);
}
