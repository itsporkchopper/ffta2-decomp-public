#include "types.h"
typedef struct { u8 type; } T;
extern T *func_020cb288(u32 id);
extern void func_020f2ec0(u32 id, u32 a, u32 b);
extern void func_020f3e7c(u32 id, s32 f);
void func_020f3f64(u32 id)
{
    T *t = func_020cb288(id);
    func_020f2ec0(id, 1, 0);
    if (t->type != 3) return;
    func_020f3e7c(id, 0);
}
