#include "types.h"
typedef struct { u16 h0, h2; u32 f4, f8, fc, f10, f14, f18; u16 h1c, h1e; u32 f20, f24; } S;
extern void func_02009594(void *p, u32 v, u32 n);
extern void func_0205361c(s32 *p);
extern void func_020850f8(u32 a, void *b, void *c);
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
        func_0205361c(a);
    }
    if (*a != -1) {
        return;
    }
    func_02009594(&s, 0, 0x28);
    s.f18 = 1;
    s.f10 = 0;
    func_020850f8(b, &s.f8, &s.f14);
    s.h0 = c;
    s.h2 = d;
    s.f10 = f;
    s.h1c = b;
    s.f18 = e;
    *a = func_02056fb4(&s);
}
