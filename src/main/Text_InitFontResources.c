#include "file_entry_slot.h"
typedef struct { u8 paletteBlockCount; u8 p1; u16 encodedGlyphLimit; void *fontWidthTable; u32 glyphImageByteCount; u32 fc; u32 f10; void *activePaletteBlocks; void *paletteSourceTable; u32 glyphTableAddress; void *f20; } TextFontResourcesView;
/* Preserve the palette copy's original order under MWCC. */
#if defined(__MWERKS__)
typedef volatile TextFontResourcesView TextPaletteCopyView;
#else
typedef TextFontResourcesView TextPaletteCopyView;
#endif
extern TextFontResourcesView gTextFontPaletteBlockCount;
extern volatile s32 gTextPaletteAndSharedMessageUnloadStateStorage;
extern u8 gFontWidthTablePath[];
extern u8 gFontPalettePath[];
extern void *Mem_AllocSigned();
extern void MI_CpuFill8(void *, u32, u32);
extern void MI_CpuCopy8(void *, void *, u32);
extern void Text_LoadFontCharacterTable(void);
extern void Text_LoadFontGlyphImages(void);
extern u32 FileEntry_Open();
extern u32 FileEntry_GetSize(FileEntrySlot *entry);
extern void *Text_AllocateFontResourceBytes(u32 n);
extern void FileEntry_ReadBlocking();
extern void FileEntry_Close();
extern void Mem_FreeThunk();
void Text_InitFontResources(void)
{
    u32 fileEntry, fileByteCount;
    u8 *paletteFile;
    void *widthTableData;
    void *paletteSourceTable;
    u32 blockCount;
    gTextFontPaletteBlockCount.f20 = Mem_AllocSigned(9, 0x2400);
    MI_CpuFill8(gTextFontPaletteBlockCount.f20, 0, 0x2400);
    gTextFontPaletteBlockCount.encodedGlyphLimit = 0;
    gTextFontPaletteBlockCount.f10 = 0;
    gTextFontPaletteBlockCount.fc = 0;
    gTextFontPaletteBlockCount.glyphImageByteCount = 0;
    gTextFontPaletteBlockCount.glyphTableAddress = 0;
    Text_LoadFontCharacterTable();
    Text_LoadFontGlyphImages();
    gTextFontPaletteBlockCount.paletteBlockCount = 0;
    gTextFontPaletteBlockCount.paletteSourceTable = (void *)(u32)gTextFontPaletteBlockCount.paletteBlockCount;
    gTextFontPaletteBlockCount.activePaletteBlocks = (void *)(u32)gTextFontPaletteBlockCount.paletteBlockCount;
    gTextPaletteAndSharedMessageUnloadStateStorage = gTextFontPaletteBlockCount.paletteBlockCount - 1;
    ((volatile TextFontResourcesView *)&gTextFontPaletteBlockCount)->fontWidthTable = (void *)(u32)gTextFontPaletteBlockCount.paletteBlockCount;
    fileEntry = FileEntry_Open(gFontWidthTablePath);
    fileByteCount = FileEntry_GetSize((FileEntrySlot *)fileEntry);
    widthTableData = Text_AllocateFontResourceBytes(fileByteCount);
    gTextFontPaletteBlockCount.fontWidthTable = widthTableData;
    FileEntry_ReadBlocking(fileEntry, widthTableData, fileByteCount);
    FileEntry_Close(fileEntry);
    fileEntry = FileEntry_Open(gFontPalettePath);
    fileByteCount = FileEntry_GetSize((FileEntrySlot *)fileEntry);
    paletteFile = Mem_AllocSigned(5, fileByteCount);
    FileEntry_ReadBlocking(fileEntry, paletteFile, fileByteCount);
    FileEntry_Close(fileEntry);
    blockCount = paletteFile[0];
    gTextFontPaletteBlockCount.paletteBlockCount = blockCount;
    gTextFontPaletteBlockCount.paletteSourceTable = Text_AllocateFontResourceBytes(blockCount << 5);
    gTextFontPaletteBlockCount.activePaletteBlocks = Text_AllocateFontResourceBytes(gTextFontPaletteBlockCount.paletteBlockCount << 5);
    paletteSourceTable = ((TextPaletteCopyView *)&gTextFontPaletteBlockCount)->paletteSourceTable;
    MI_CpuCopy8(paletteFile + 1, paletteSourceTable, ((TextPaletteCopyView *)&gTextFontPaletteBlockCount)->paletteBlockCount << 5);
    MI_CpuCopy8(paletteFile + 1, gTextFontPaletteBlockCount.activePaletteBlocks, gTextFontPaletteBlockCount.paletteBlockCount << 5);
    Mem_FreeThunk(paletteFile);
}
