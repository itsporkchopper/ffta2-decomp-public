#include "types.h"
typedef struct O O;
struct O { u8 pad0[8]; void *p; u32 flags; u32 f10; u32 f14; };
extern s32 FSi_TranslateCommand(O *, u32);
extern void func_0200ae3c(O *, s32);
extern O *func_0200ba5c(void *);
extern void func_0200bc70(O *);
BOOL func_0200bd04(O *o) {
    s32 r = FSi_TranslateCommand(o, o->f10);
    O *n;
    func_0200ae3c(o, r);
    n = func_0200ba5c(o->p);
    if (n != 0) func_0200bc70(n);
    return o->f14 == 0;
}
