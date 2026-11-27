#include "types.h"
extern s32 data_0211c9a8;
extern u8 gBattleVisualUnitPairScriptEntryArgumentFormat[];
extern void Heap_FreeById(s32, void *);
void Text_ReleaseFontPaletteAllocation(void)
{
    if (data_0211c9a8 != -1) {
        Heap_FreeById(9, gBattleVisualUnitPairScriptEntryArgumentFormat + 8);
    }
}
