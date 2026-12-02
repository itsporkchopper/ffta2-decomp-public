#include "file_entry_slot.h"
typedef struct { u8 pad[0xc]; u32 characterTableAddress; u32 characterTableByteCount; } TextFontResourcesView;
extern u8 gFontUseMojiTablePath[];
extern TextFontResourcesView gTextFontPaletteBlockCount;
extern u32 FileEntry_Open(void *);
extern u32 FileEntry_GetSize(FileEntrySlot *entry);
extern void *Text_AllocateFontResourceBytes(u32 byteCount);
extern void FileEntry_ReadBlocking(u32, u32, u32);
extern void FileEntry_Close(u32);
void Text_LoadFontCharacterTable(void)
{
    u32 fileEntry = FileEntry_Open(gFontUseMojiTablePath);
    u32 byteCount = FileEntry_GetSize((FileEntrySlot *)fileEntry);
    gTextFontPaletteBlockCount.characterTableByteCount = byteCount;
    gTextFontPaletteBlockCount.characterTableAddress = (u32)Text_AllocateFontResourceBytes(byteCount);
    FileEntry_ReadBlocking(fileEntry, gTextFontPaletteBlockCount.characterTableAddress, gTextFontPaletteBlockCount.characterTableByteCount);
    FileEntry_Close(fileEntry);
}
