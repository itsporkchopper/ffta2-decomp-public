#include "types.h"
extern void GX_BeginLoadClearImage(void);
extern void GX_LoadClearImageDepth(u32 a, u32 b);
extern void GX_EndLoadClearImage(void);
void GraphicsTransfer_LoadClearImageDepth(u32 source, u32 b, u32 byteCount)
{
    GX_BeginLoadClearImage();
    GX_LoadClearImageDepth(source, byteCount);
    GX_EndLoadClearImage();
}
