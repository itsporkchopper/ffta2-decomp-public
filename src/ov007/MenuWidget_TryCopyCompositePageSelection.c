#include "types.h"
extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern void MenuWidget_CopyCompositePageSelection(u8 *a, u8 *b);
u32 MenuWidget_TryCopyCompositePageSelection(u8 *a, u8 *b)
{
    if (a == 0 || b == 0) return 0;
    MI_CpuFill8(b, 0, 2);
    if (a[0x7c] == 4) {
        MenuWidget_CopyCompositePageSelection(a, b);
    } else {
        return 0;
    }
    return 1;
}
