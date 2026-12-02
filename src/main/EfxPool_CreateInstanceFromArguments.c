#include "types.h"

typedef struct {
    u32 w0;
    u32 w4;
    u32 w8;
    u32 handle;
    u32 attachmentSignalCallbackAddress;
    u32 attachmentSignalArgument;
    u32 w18;
    u32 w1c;
    u8 cameraFocusTileX;
    u8 cameraFocusTileY;
    u8 pad22[2];
    u32 instanceCreationFlags;
    u32 pad28[2];
} Req;

extern void MI_CpuFill8(void *, u32, u32);
extern void Mem_SetAllocMode(u32);
extern void Mem_ResetAllocMode(void);
extern u32 EfxPool_CreateInstance(Req *);

u32 EfxPool_CreateInstanceFromArguments(u32 handle, u32 attachmentSignalCallbackAddress, u32 attachmentSignalArgument, u8 cameraFocusTileX, u8 cameraFocusTileY, u32 instanceCreationFlags)
{
    Req request;
    u32 res;

    MI_CpuFill8(&request, 0, 0x30);
    request.handle = handle;
    request.attachmentSignalCallbackAddress = attachmentSignalCallbackAddress;
    request.attachmentSignalArgument = attachmentSignalArgument;
    request.cameraFocusTileX = cameraFocusTileX;
    request.cameraFocusTileY = cameraFocusTileY;
    request.instanceCreationFlags = instanceCreationFlags;
    Mem_SetAllocMode(5);
    res = EfxPool_CreateInstance(&request);
    Mem_ResetAllocMode();
    return res;
}
