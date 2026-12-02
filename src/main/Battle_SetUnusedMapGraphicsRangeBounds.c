#include "battle_context.h"
extern BattleContext *Battle_GetContext(void);
extern void Map_GetUnusedTextureMemoryRange(s32 *rangeStartOut, s32 *rangeSizeOut);
extern void Map_GetUnusedPaletteMemoryRange(s32 *rangeStartOut, s32 *rangeSizeOut);
typedef struct { s32 rangeStart, rangeEnd; } RangePoolBoundsView;
void Battle_SetUnusedMapGraphicsRangeBounds(void)
{
    s32 rangeStart, rangeSize;
    Map_GetUnusedTextureMemoryRange(&rangeStart, &rangeSize);
    ((RangePoolBoundsView *)Battle_GetContext()->spriteAnimManager.texturePool)->rangeStart = rangeStart;
    ((RangePoolBoundsView *)Battle_GetContext()->spriteAnimManager.texturePool)->rangeEnd = rangeStart + rangeSize;
    Map_GetUnusedPaletteMemoryRange(&rangeStart, &rangeSize);
    ((RangePoolBoundsView *)Battle_GetContext()->spriteAnimManager.palettePool)->rangeStart = rangeStart;
    ((RangePoolBoundsView *)Battle_GetContext()->spriteAnimManager.palettePool)->rangeEnd = rangeStart + rangeSize;
}
