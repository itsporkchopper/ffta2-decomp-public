#include "types.h"
extern void GX_BeginLoadClearImage(void);
extern void GX_LoadClearImageColor(u32 a, u32 b);
extern void GX_EndLoadClearImage(void);
void GraphicsTransfer_LoadClearImageColor(u32 source, u32 b, u32 byteCount)
{
    GX_BeginLoadClearImage();
    GX_LoadClearImageColor(source, byteCount);
    GX_EndLoadClearImage();
}
