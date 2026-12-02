#include "file_entry_slot.h"
typedef struct { u32 fileEntry, readBufferAddress; } ResourceLoadHandleView;
extern const char gMenuNcPakPathFmt[];
typedef struct { u32 packedIndex, f4, f8, fc; } MenuGraphicsControlView;
extern MenuGraphicsControlView gMenuGraphicsControl;
extern u32 Language_GetResourceCode(void);
extern void OS_SPrintf(char *buf, const char *fmt, u32 n);
extern u32 FileEntry_OpenPacked(u32 packedIndex, char *buf, u32 entryIndex, u32 queuePartition);
extern u32 FileEntry_GetSize(FileEntrySlot *entry);
extern void FileEntry_Close(u32 slot);
extern u32 Mem_AllocByCategory(u32 signedSize, u32 category);
extern void FileEntry_StartRead(u32 entry, u32 destinationAddress, u32 byteCount);
s32 MenuGraphics_BeginResourceLoad(ResourceLoadHandleView *handle, u32 entryIndex, u32 allocationCategory)
{
    char buf[0x40];
    u32 fileEntrySize;
    OS_SPrintf(buf, gMenuNcPakPathFmt, Language_GetResourceCode());
    handle->fileEntry = FileEntry_OpenPacked(gMenuGraphicsControl.packedIndex, buf, entryIndex, 1);
    fileEntrySize = FileEntry_GetSize((FileEntrySlot *)handle->fileEntry);
    if (fileEntrySize == 0) {
        FileEntry_Close(handle->fileEntry);
        handle->fileEntry = 0;
        return 0;
    }
    handle->readBufferAddress = Mem_AllocByCategory(fileEntrySize, allocationCategory);
    FileEntry_StartRead(handle->fileEntry, handle->readBufferAddress, fileEntrySize);
    return 1;
}
