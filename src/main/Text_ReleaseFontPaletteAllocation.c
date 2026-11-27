#include "types.h"
extern s32 gTextPaletteAndSharedMessageUnloadStateStorage;
extern u8 gBattleVisualUnitPairScriptEntryArgumentFormat[];
extern void Heap_FreeById(s32, void *);
void Text_ReleaseFontPaletteAllocation(void)
{
    if (gTextPaletteAndSharedMessageUnloadStateStorage != -1) {
        Heap_FreeById(9, gBattleVisualUnitPairScriptEntryArgumentFormat + 8);
    }
}
