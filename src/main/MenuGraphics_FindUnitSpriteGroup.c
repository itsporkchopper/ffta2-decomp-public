#include "types.h"
typedef struct { u32 a, b; } P8;
extern s32 MenuGraphics_FindUnitTransferSlotIndex(u32 k);
typedef struct { u8 pad[0xc]; P8 *tab; } T;
extern T gMenuGraphicsSharedSubObjResource5LoadPrefix;
P8 *MenuGraphics_FindUnitSpriteGroup(u32 *p)
{
    s32 i;
    if (p == 0 || *p == 0) return 0;
    i = MenuGraphics_FindUnitTransferSlotIndex(*p);
    if (i == -1) return 0;
    return &gMenuGraphicsSharedSubObjResource5LoadPrefix.tab[i];
}
