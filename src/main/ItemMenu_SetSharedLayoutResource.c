#include "types.h"

typedef struct { u32 f0; u32 f4; } H;
extern H gItemMenuControlStateStorage;

void ItemMenu_SetSharedLayoutResource(u32 sharedLayoutResource)
{
    gItemMenuControlStateStorage.f4 = sharedLayoutResource;
}
