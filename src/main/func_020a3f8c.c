#include "types.h"
extern s32 func_0201fe48(s32);
extern s32 func_0201fe38(s32);
extern s32 func_0201fea0(s32);
extern s32 Mem_AllocFromHeap(s32, s32, s32, s32);
extern void func_0201ffa4(s32, s32, s32);
extern void func_0201ffe8(s32);
s32 func_020a3f8c(s32 a, s32 b, s32 m) {
    s32 r4, r5 = 0, r6, f, mm;
    if (m == 1) {
        return func_0201fe48(a);
    }
    r4 = func_0201fe38(a);
    r6 = func_0201fea0(r4);
    if (r6 > 0) {
        mm = r6;
        f = r6 < 0 ? r5 : (mm = r6, 1);
        r5 = Mem_AllocFromHeap(b, mm >= 0 ? mm : -mm, 2, f);
        func_0201ffa4(r4, r5, mm);
    }
    func_0201ffe8(r4);
    return r5;
}
