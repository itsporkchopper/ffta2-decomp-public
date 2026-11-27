#include "types.h"
typedef struct { u32 a, b; } P8;
extern s32 func_020a5b1c(u32 k);
typedef struct { u8 pad[0xc]; P8 *tab; } T;
extern T data_02130da0;
P8 *MenuGraphics_FindUnitSpriteGroup(u32 *p)
{
    s32 i;
    if (p == 0 || *p == 0) return 0;
    i = func_020a5b1c(*p);
    if (i == -1) return 0;
    return &data_02130da0.tab[i];
}
