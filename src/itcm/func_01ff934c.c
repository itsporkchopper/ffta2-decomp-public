#include "types.h"
extern void GX_BeginLoadClearImage(void);
extern void GX_LoadClearImageColor(u32 a, u32 b);
extern void GX_EndLoadClearImage(void);
void func_01ff934c(u32 a, u32 b, u32 c)
{
    GX_BeginLoadClearImage();
    GX_LoadClearImageColor(a, c);
    GX_EndLoadClearImage();
}
