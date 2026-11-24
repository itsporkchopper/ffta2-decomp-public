#include "types.h"
typedef struct { u8 pad[0x10]; s32 f10; } S;
extern S *func_0201fce4(s32, s32, s32, s32);
extern s32 func_0201fea0(S *);
extern s32 Mem_AllocFromHeap(s32, s32, s32, s32);
extern void func_0201ff60(S *, s32, s32);
extern void func_0201ffa4(S *, s32, s32);
extern void func_0201ffe8(S *);
s32 func_020a4004(s32 a, s32 b, s32 c, s32 d, s32 mode, s32 x) {
    S *s;
    s32 r4, r6, f, m;
    r4 = 0;
    s = func_0201fce4(a, b, c, *(s8 *)&x);
    r6 = func_0201fea0(s);
    if (mode == 1) {
        m = r6;
        f = r6 < 0 ? r4 : (m = r6, 1);
        r4 = Mem_AllocFromHeap(d, m >= 0 ? m : -m, 2, f);
        func_0201ff60(s, r4, m);
        s->f10 = r4;
        return (s32)s;
    }
    if (r6 > 0) {
        m = r6;
        f = r6 < 0 ? r4 : (m = r6, 1);
        r4 = Mem_AllocFromHeap(d, m >= 0 ? m : -m, 2, f);
        func_0201ffa4(s, r4, m);
    }
    func_0201ffe8(s);
    return r4;
}
