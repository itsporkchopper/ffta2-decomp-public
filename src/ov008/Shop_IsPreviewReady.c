#include "types.h"

typedef struct {
    u8 pad[0xc];
    u32 fc;
} G;

extern G gShop;

u32 Shop_IsPreviewReady(void)
{
    return gShop.fc;
}
