#include "types.h"
extern u32 Unit_GetProperty(void *a, s32 b);
extern void func_0205d654(void *a);
extern void func_020baa44(void *a);
extern s32 func_02065f28(void *a);
extern void func_02098bf8(void *a);
static inline BOOL tst(void *p) { return (Unit_GetProperty(p, 8) & 1) != 0; }
void func_0205d69c(void *o)
{
    func_0205d654(o);
    if (tst(o)) {
        func_020baa44(o);
        return;
    }
    if (func_02065f28(o) == 0) return;
    func_02098bf8(o);
}
