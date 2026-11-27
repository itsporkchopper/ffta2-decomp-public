#include "types.h"

typedef struct { u32 f0; u32 f4; } H;
extern H gItemMenuControlStateStorage;

u32 ItemMenu_GetSharedLayoutResource(void)
{
    return gItemMenuControlStateStorage.f4;
}
