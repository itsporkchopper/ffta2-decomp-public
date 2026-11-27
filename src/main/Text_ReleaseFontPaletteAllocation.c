#include "types.h"
extern s32 data_0211c9a8;
extern u8 data_0211c9a0[];
extern void Heap_FreeById(s32, void *);
void Text_ReleaseFontPaletteAllocation(void)
{
    if (data_0211c9a8 != -1) {
        Heap_FreeById(9, data_0211c9a0 + 8);
    }
}
