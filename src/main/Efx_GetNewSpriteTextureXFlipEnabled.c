#include "types.h"

extern struct {
    u32 w0;
    u32 w4;
} data_02128300;

u32 Efx_GetNewSpriteTextureXFlipEnabled(void)
{
    return data_02128300.w4;
}
