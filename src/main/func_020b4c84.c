#include "types.h"

extern s32 func_020ca97c(void *p);
extern void HitRects_Unregister(void *p);
extern void func_020b4c24(void *w, void *p, s32 a, u32 b);
extern void HitRects_Register(void *p);
extern void HitRects_SetEnabled(void *p, u32 b);

void func_020b4c84(void *w, u8 *p, s32 a, u32 b)
{
    s32 t;

    if (w == 0 || p == 0) {
        return;
    }
    t = func_020ca97c(p);
    if (t != 0) {
        HitRects_Unregister(p);
    }
    func_020b4c24(w, p, a, b);
    if (t != 0) {
        HitRects_Register(p);
    }
    HitRects_SetEnabled(p, p[0x142]);
}
