#include "menu_graphics_resource.h"
#include "file_entry_slot.h"
extern u32 FileEntry_IsDone(FileEntrySlot *entry);
extern void FileEntry_Close(FileEntrySlot *slot);
extern void MI_CpuCopy8(void *source, void *destination, u32 byteCount);
extern u32 Mem_AllocByCategory(u32 signedSize, u32 category);
extern u32 ResourceHeap_Alloc(u32 heapId, u32 sizeBytes);
extern u32 Mem_AllocSigned(u32 heapId, u32 signedSize);
extern void Mem_FreeAny(void *ptr);
s32 MenuGraphics_FinishTilemapLoad(MenuGraphicsTilemapResource *tilemap)
{
    u32 heapId;
    FileEntrySlot *fileEntry = (FileEntrySlot *)tilemap->fileHandle;
    if (fileEntry == 0) return 1;
    if (FileEntry_IsDone(fileEntry) != 0) {
        heapId = 5;
        if (tilemap->useHeapId) {
            heapId = tilemap->heapId;
        }
        FileEntry_Close((FileEntrySlot *)tilemap->fileHandle);
        tilemap->fileHandle = 0;
        MI_CpuCopy8(tilemap->readBuffer, &tilemap->unk_08, 4);
        MI_CpuCopy8(tilemap->readBuffer + 4, &tilemap->unk_0c, 4);
        MI_CpuCopy8(tilemap->readBuffer + 8, &tilemap->unk_10, 4);
        MI_CpuCopy8(tilemap->readBuffer + 12, &tilemap->tilemapByteCount, 4);
        if (tilemap->allocByCategory == 1) {
            tilemap->tilemapData = (u8 *)Mem_AllocByCategory(tilemap->tilemapByteCount, 0);
        } else if (tilemap->allocFromResourceHeap == 1) {
            tilemap->tilemapData = (u8 *)ResourceHeap_Alloc(4, tilemap->tilemapByteCount);
        } else {
            tilemap->tilemapData = (u8 *)Mem_AllocSigned(heapId, tilemap->tilemapByteCount);
        }
        MI_CpuCopy8(tilemap->readBuffer + 16, tilemap->tilemapData, tilemap->tilemapByteCount);
        tilemap->screenOffset = -1;
        Mem_FreeAny(tilemap->readBuffer);
        tilemap->readBuffer = 0;
        return 1;
    }
    return 0;
}
