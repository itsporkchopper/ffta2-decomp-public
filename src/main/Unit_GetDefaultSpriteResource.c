#include "types.h"

extern u32 Unit_GetProperty(u32, u32);
extern u32 Unit_GetDataProperty(u32, u32);

static inline BOOL bit(u32 h) { return (Unit_GetProperty(h, 8) & 1) != 0; }

u16 Unit_GetDefaultSpriteResource(u32 h)
{
    if (bit(h)) {
        return Unit_GetDataProperty(h, 0x55);
    }
    return Unit_GetDataProperty(h, 0x53);
}
