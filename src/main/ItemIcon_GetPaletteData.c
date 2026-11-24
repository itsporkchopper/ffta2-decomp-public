#include "types.h"
typedef struct { void *f0; u32 f4; void *f8; u32 fc; } E;
extern E gItemIconLoadSlots[];
void *ItemIcon_GetPaletteData(void)
{
    return gItemIconLoadSlots[3].f8;
}
