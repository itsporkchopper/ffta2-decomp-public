#include "types.h"

extern struct { u8 pad[9]; u8 f9; } data_0212ee1e;

u8 Scene_GetCommonResourceRequestFlag(void)
{
    return data_0212ee1e.f9;
}
