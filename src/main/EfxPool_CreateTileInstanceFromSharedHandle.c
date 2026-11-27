#include "types.h"

typedef struct {
    u8 primaryBattleSlot;
    u8 pad1[3];
    u32 initialDataAddress;
    u32 initialDataByteCount;
    u32 handle;
    u32 attachmentSignalCallbackAddress;
    u32 attachmentSignalArgument;
    u8 pad18[8];
    u8 cameraFocusTileX;
    u8 cameraFocusTileY;
    u8 pad22[0x30 - 0x22];
} EfxPoolSharedTileInstanceRequestView;

extern u32 gEfxPoolSharedMagicResourceHandle;
extern u32 gEfxPoolSharedTileInitialByteStorage;
extern void MI_CpuFill8(void *, u32, u32);
extern void EfxPool_CreateInstance(EfxPoolSharedTileInstanceRequestView *);

void EfxPool_CreateTileInstanceFromSharedHandle(u8 cameraFocusTileX, u8 cameraFocusTileY, u32 attachmentSignalCallbackAddress, u32 attachmentSignalArgument)
{
    EfxPoolSharedTileInstanceRequestView instanceRequest;

    MI_CpuFill8(&instanceRequest, 0, 0x30);
    instanceRequest.handle = gEfxPoolSharedMagicResourceHandle;
    instanceRequest.cameraFocusTileX = cameraFocusTileX;
    instanceRequest.cameraFocusTileY = cameraFocusTileY;
    instanceRequest.attachmentSignalCallbackAddress = attachmentSignalCallbackAddress;
    instanceRequest.attachmentSignalArgument = attachmentSignalArgument;
    instanceRequest.initialDataByteCount = 1;
    instanceRequest.initialDataAddress = (u32)&gEfxPoolSharedTileInitialByteStorage;
    EfxPool_CreateInstance(&instanceRequest);
}
