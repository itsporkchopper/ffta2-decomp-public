#include "efx_transform_attachment.h"

void Curve_InitAttachedPositionState(EfxAttachmentPositionCache *cache, u16 key)
{
    cache->unk44 = -1;
    cache->key = key;
    cache->cacheValid = 0;
}
