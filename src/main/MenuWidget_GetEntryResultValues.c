#include "types.h"
extern void *func_020cb288();
extern void func_020f26a0(void *, u32, u32);
void MenuWidget_GetEntryResultValues(u32 a, u32 b, u32 c)
{
    void *r = func_020cb288();
    if (r == 0 || b == 0) {
        return;
    }
    func_020f26a0(r, b, c);
}
