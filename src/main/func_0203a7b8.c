#include "types.h"
extern s32 func_0203a760(s32, s32);
extern void *func_02042724(void);
extern void MI_CpuFill8(void *, s32, s32);
extern void func_0203a788(void *, s32, s32, s32);
void *func_0203a7b8(s32 a, s32 b, s32 c) {
    s32 sz;
    void *o;
    sz = func_0203a760(a, b);
    o = func_02042724();
    MI_CpuFill8(o, 0, sz);
    func_0203a788(o, a, b, c);
    return o;
}
