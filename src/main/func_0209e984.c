#include "types.h"
typedef struct { u32 p0[2]; u32 f8; u32 pc[4]; void *f1c; } S;
extern s32 Unit_ResolveSelector(u32 a);
extern void MenuGraphics_EnsureKeyedVisualTask(s32 o, u32 b);
extern void func_020e7dac(s32 o);
extern void func_020e7d08(void);
s32 func_0209e984(S *s, u8 *a) {
    s32 o = Unit_ResolveSelector(a[2]);
    if (a[4] != 0) MenuGraphics_EnsureKeyedVisualTask(o, a[3]); else func_020e7dac(o);
    s->f1c = func_020e7d08;
    s->f8 = o;
    return 0x16;
}
