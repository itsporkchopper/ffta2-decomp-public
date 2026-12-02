#include "menu_graphics_unit_resource_io.h"
extern void MI_CpuCopy8(void *source, void *destination, u32 byteCount);
extern void Mem_FreeThunk(void *ptr);
void MenuGraphics_CopyUnitImageFromReadBuffer(void *imageDestination, u8 **readBufferInOut, s32 imageIndex, s32 freeBuffer)
{
    u8 *base = *readBufferInOut;
    s32 imageByteOffset = imageIndex * 0x280 + 0x21;
    MI_CpuCopy8(base + imageByteOffset, imageDestination, 0x280);
    if (freeBuffer == 0) return;
    Mem_FreeThunk(*readBufferInOut);
    *readBufferInOut = 0;
}
