#include "types.h"
extern void GX_BeginLoadClearImage(void);
extern void GX_LoadClearImageDepth(u32 a, u32 b);
extern void GX_EndLoadClearImage(void);
void GraphicsTransfer_LoadClearImageDepth(u32 a, u32 b, u32 c)
{
    GX_BeginLoadClearImage();
    GX_LoadClearImageDepth(a, c);
    GX_EndLoadClearImage();
}
