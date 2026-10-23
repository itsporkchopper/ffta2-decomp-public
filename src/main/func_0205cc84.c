#include "types.h"
extern void *func_020b5424(void *a, s32 b);
extern void func_02042d8c(void *a, void *b, void *c);
void func_0205cc84(void *a, void *b, void *c)
{
    void *r = func_020b5424(a, 0x45);
    func_02042d8c(r, b, c);
}
