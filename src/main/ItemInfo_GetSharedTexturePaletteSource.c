#include "types.h"

extern struct { u8 pad[0x14]; u8 *f14; } data_02132b08;

u8 *ItemInfo_GetSharedTexturePaletteSource(void)
{
    if (data_02132b08.f14 != 0) {
        return data_02132b08.f14 + 0xe;
    }
    return (u8 *)0x050006e0;
}
