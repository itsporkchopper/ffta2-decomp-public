#include "types.h"
typedef struct { u32 p0[2]; u32 f8; u32 pc[4]; void *f1c; } S;
extern void func_0206f0bc(u32 a);
extern void func_020e70ac(void);
extern void func_020e7098(void);
extern void func_0206f124(void);
s32 func_0209e8cc(S *s, u8 *a) {
    func_0206f0bc(a[2] != 0);
    if (a[2] != 0) func_020e70ac(); else func_020e7098();
    s->f1c = func_0206f124;
    return 0x15;
}
