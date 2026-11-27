#include "types.h"
extern void *func_020cb288();
extern void MenuWidget_DecodeEntryResultValues(void *, u32, u32);
void MenuWidget_GetEntryResultValues(u32 a, u32 b, u32 c)
{
    void *r = func_020cb288();
    if (r == 0 || b == 0) {
        return;
    }
    MenuWidget_DecodeEntryResultValues(r, b, c);
}
