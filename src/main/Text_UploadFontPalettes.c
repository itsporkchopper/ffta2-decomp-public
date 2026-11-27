#include "types.h"
extern void Heap_FreeById(s32, void *);
extern s32 Heap_AllocById(s32, s32);
extern void GraphicsTransfer_QueuePaletteBuffer(u32, s32, s32, s32);
extern u8 gBattleVisualUnitPairScriptEntryArgumentFormat[];
extern s32 gTextPaletteAndSharedMessageUnloadStateStorage;
extern u8 gTextFontPaletteBlockCount[];
void Text_UploadFontPalettes(void){
    s32 r;
    u32 count;
    u32 target;
    if (gTextPaletteAndSharedMessageUnloadStateStorage != -1) Heap_FreeById(9, gBattleVisualUnitPairScriptEntryArgumentFormat + 8);
    r = Heap_AllocById(9, gTextFontPaletteBlockCount[0] << 5);
    *(volatile s32 *)&gTextPaletteAndSharedMessageUnloadStateStorage = r;
    count = ((volatile u8 *)gTextFontPaletteBlockCount)[0];
    target = *(volatile u32 *)(gTextFontPaletteBlockCount + 0x14);
    GraphicsTransfer_QueuePaletteBuffer(target, r, count << 5, 0);
}
