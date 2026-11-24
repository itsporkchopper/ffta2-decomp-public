#include "types.h"
typedef struct { u16 h0, h2; u32 f4, f8, fc, f10, f14, f18; u16 h1c, h1e; u32 f20, f24; } S;
extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern void Obj_DestroyById(s32 *p);
extern void Msg_GetString(u32 a, void *b, void *c);
extern s32 func_02056fb4(S *s);
void func_02102d6c(s32 *a, u16 b, u16 c, u16 d, u32 e, u16 *p, u32 f)
{
    S s;
    if (p != 0) {
        if (*p == b) {
            return;
        }
        *p = b;
    }
    if (*a != -1) {
        Obj_DestroyById(a);
    }
    if (*a != -1) {
        return;
    }
    MI_CpuFill8(&s, 0, 0x28);
    s.f18 = 1;
    s.f10 = 0;
    Msg_GetString(b, &s.f8, &s.f14);
    s.h0 = c;
    s.h2 = d;
    s.f10 = f;
    s.h1c = b;
    s.f18 = e;
    *a = func_02056fb4(&s);
}
