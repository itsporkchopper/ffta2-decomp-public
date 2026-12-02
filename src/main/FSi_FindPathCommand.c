#include "fs_default_commands.h"
typedef struct { u32 archive, ownIdAndIndex, position; } FsDirPosition;
typedef struct { u32 archive, fileId; } FsArchiveFileId;
typedef struct { u32 archive; u32 f4; u32 dirPosition; u32 isDirectory; u32 nameLength; u8 name[0x80]; } FsDirEntry;
typedef struct { u8 pad0[0x20]; FsDirPosition dirPosition; u32 parentDirId; FsDirPosition requestedPosition; u8 *path; u32 isDirectory; FsDirPosition *out; } FsFileState;
extern s32 FSi_TranslateCommand(FsFileState *, u32);
extern s32 FSi_StrNICmp(u8 *, u8 *, u32);
extern void FSi_SeekDirDirect(FsFileState *, u32);
s32 FSi_FindPathCommand(FSFile *request) {
    FsFileState *file = (FsFileState *)request;
    FsDirEntry entry;
    u8 *path = file->path;
    u32 isDirectory = file->isDirectory;
    s32 nameLength;
    u32 k;
    u32 wantDirectory;
    u32 firstChar;
    FSi_TranslateCommand(file, 2);
    firstChar = *path;
    if (firstChar != 0) {
        do {
            nameLength = 0;
            goto cond;
        body:
            nameLength++;
        cond:
            wantDirectory = path[nameLength];
            k = 0;
            if (wantDirectory != 0 && wantDirectory != 0x2f && wantDirectory != 0x5c) k = 1;
            if (k) goto body;
            if (wantDirectory == 0 && isDirectory == 0) {
            } else {
                wantDirectory = 1;
            }
            if (nameLength == 0) return 1;
            if (firstChar == 0x2e) {
                if (nameLength == 1) {
                    path += 1;
                    goto next;
                }
                if ((nameLength == 2) & (path[1] == 0x2e)) {
                    if (*(u16 *)((u8 *)file + 0x24) != 0) FSi_SeekDirDirect(file, *(u32 *)((u8 *)file + 0x2c));
                    path += 2;
                    goto next;
                }
            }
            if (nameLength > 0x7f) return 1;
            *(FsDirEntry **)((u8 *)file + 0x30) = &entry;
            *(u32 *)((u8 *)file + 0x34) = 0;
            for (;;) {
                if (FSi_TranslateCommand(file, 3) != 0) return 1;
                if (wantDirectory == entry.isDirectory && nameLength == entry.nameLength) {
                    if (FSi_StrNICmp(path, entry.name, nameLength) == 0) break;
                }
            }
            if (wantDirectory != 0) {
                file->requestedPosition = *(FsDirPosition *)&entry;
                path += nameLength;
                FSi_TranslateCommand(file, 2);
            } else {
                if (isDirectory != 0) return 1;
                *(FsArchiveFileId *)file->out = *(FsArchiveFileId *)&entry;
                return 0;
            }
        next:
            path += (*path != 0);
            firstChar = *path;
        } while (firstChar != 0);
    }
    if (isDirectory == 0) return 1;
    *file->out = file->dirPosition;
    return 0;
}
