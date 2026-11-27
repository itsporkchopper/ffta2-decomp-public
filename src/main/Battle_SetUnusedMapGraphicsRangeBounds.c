#include "types.h"
extern u8 *Battle_GetContext(void);
extern void Map_GetUnusedTextureMemoryRange(s32 *a, s32 *b);
extern void Map_GetUnusedPaletteMemoryRange(s32 *a, s32 *b);
typedef struct { s32 a, b; } P;
void Battle_SetUnusedMapGraphicsRangeBounds(void)
{
    s32 a, b;
    Map_GetUnusedTextureMemoryRange(&a, &b);
    (*(P **)(Battle_GetContext() + 0x9d98))->a = a;
    (*(P **)(Battle_GetContext() + 0x9d98))->b = a + b;
    Map_GetUnusedPaletteMemoryRange(&a, &b);
    (*(P **)(Battle_GetContext() + 0x9d9c))->a = a;
    (*(P **)(Battle_GetContext() + 0x9d9c))->b = a + b;
}
