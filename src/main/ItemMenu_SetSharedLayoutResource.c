#include "types.h"

typedef struct { u32 f0; u32 sharedLayoutResource; } H;
extern H gItemMenuControlStateStorage;

void ItemMenu_SetSharedLayoutResource(u32 sharedLayoutResource)
{
    gItemMenuControlStateStorage.sharedLayoutResource = sharedLayoutResource;
}
