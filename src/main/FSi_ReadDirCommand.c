#include "fs_default_commands.h"
typedef struct FsArchiveState FsArchiveState;
typedef struct { u32 archive; u16 entryId; u16 h6; u32 dirPosition; u32 isDirectory; u32 nameLength; u8 name[1]; } FsDirEntry;
typedef struct { FsArchiveState *archive; u32 pos; } FsTableCursor;
typedef struct { u8 pad0[8]; FsArchiveState *archive; u8 pad[0x1a]; u16 fileIndex; u32 dirPosition; u32 parentDirId; FsDirEntry *entry; u32 skipName; } FsFileState;
typedef struct { u8 nameFlags; u8 pad; u16 directoryId; } FsEntryHeader;
extern s32 FSi_ReadTable(FsTableCursor *, void *, u32);
s32 FSi_ReadDirCommand(FSFile *request) {
    FsFileState *dir = (FsFileState *)request;
    FsDirEntry *entry = dir->entry;
    FsTableCursor tableCursor;
    FsEntryHeader entryHeader;
    s32 result;
    s32 nameFlags;
    tableCursor.archive = dir->archive;
    tableCursor.pos = dir->dirPosition;
    result = FSi_ReadTable(&tableCursor, &entryHeader, 1);
    if (result != 0) return result;
    nameFlags = entryHeader.nameFlags;
    entry->nameLength = nameFlags & 0x7f;
    entry->isDirectory = (nameFlags >> 7) & 1;
    if (entry->nameLength == 0) return 1;
    if (dir->skipName == 0) {
        result = FSi_ReadTable(&tableCursor, entry->name, entry->nameLength);
        if (result != 0) return result;
        entry->name[entry->nameLength] = 0;
    } else {
        tableCursor.pos += entry->nameLength;
    }
    if (entry->isDirectory != 0) {
        result = FSi_ReadTable(&tableCursor, &entryHeader.directoryId, 2);
        if (result != 0) return result;
        entry->archive = (u32)dir->archive;
        entry->entryId = entryHeader.directoryId & 0xfff;
        entry->h6 = 0;
        entry->dirPosition = 0;
    } else {
        entry->archive = (u32)dir->archive;
        *(u32 *)&entry->entryId = dir->fileIndex;
        dir->fileIndex++;
    }
    dir->dirPosition = tableCursor.pos;
    return result;
}
