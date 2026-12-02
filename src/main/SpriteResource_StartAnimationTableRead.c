#include "sprite_resource.h"
extern u8 gNaUnitAnimTablePath[];
extern u32 FileEntry_Open(void *pathAddress);
extern u32 FileEntry_GetSize(u32 entry);
extern void FileEntry_StartRead(u32 entry, u32 destinationAddress, u32 byteCount);
void SpriteResource_StartAnimationTableRead(SpriteResourceCache *cache, u32 *readRequest)
{
    u32 fileSize;
    readRequest[0] = FileEntry_Open(gNaUnitAnimTablePath);
    fileSize = FileEntry_GetSize(readRequest[0]);
    readRequest[1] = ((u32 (*)(void))cache->allocFallbackBuffer)();
    FileEntry_StartRead(readRequest[0], readRequest[1], fileSize);
}
