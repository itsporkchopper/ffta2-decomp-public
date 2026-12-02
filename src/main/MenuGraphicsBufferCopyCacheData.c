#include "types.h"

typedef struct {
    u16 resourceId;
    u16 reserved;
    u32 byteCount;
    void *buffer;
} MenuGraphicsBufferCopyCacheEntry;

MenuGraphicsBufferCopyCacheEntry gMenuGraphicsBufferCopyCacheEntries[12];
