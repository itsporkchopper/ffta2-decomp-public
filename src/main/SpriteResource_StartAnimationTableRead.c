#include "types.h"
typedef struct {
    u8 pad[0x3ddc];
    u32 (*allocFallbackBuffer)(void);
} C;
extern u8 gNaUnitAnimTablePath[];
extern u32 FileEntry_Open(void *p);
extern u32 FileEntry_GetSize(u32 h);
extern void FileEntry_StartRead(u32 a, u32 b, u32 c);
void SpriteResource_StartAnimationTableRead(C *cache, u32 *readRequest)
{
    u32 fileSize;
    readRequest[0] = FileEntry_Open(gNaUnitAnimTablePath);
    fileSize = FileEntry_GetSize(readRequest[0]);
    readRequest[1] = cache->allocFallbackBuffer();
    FileEntry_StartRead(readRequest[0], readRequest[1], fileSize);
}
