#include "types.h"

typedef struct {
    u32 pad[4];
    u16 f10;
    u8 f12;
    u32 f14;
    u32 f18;
    s32 f1c;
    u32 f20;
} S;

extern void func_02040c18(S *s);
extern void func_02040d08(S *s);
extern void func_02009650(u8 *src, void *dst, u32 n);
extern u32 func_02030214(u32 n, u32 b);

u8 *func_02040c88(S *s, u8 *p)
{
    func_02040c18(s);
    func_02009650(p, &s->f10, 2);
    func_02009650(p + 2, &s->f12, 1);
    func_02009650(p + 3, &s->f14, 4);
    s->f18 = func_02030214(s->f14, 0);
    s->f20 = func_02030214(s->f14, 0);
    func_02009650(p + 7, (void *)s->f18, s->f14);
    func_02040d08(s);
    return p + 7;
}
