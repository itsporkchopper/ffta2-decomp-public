#include "fs_default_commands.h"
typedef struct { u32 f0; u16 entryId; u16 h6; u32 dirPosition; u32 isDirectory; u32 nameLength; u8 name[0x80]; } FsDirEntry;
typedef struct { u32 packedName; } FsArchiveState;
typedef struct FsPathRequestState FsPathRequestState;
struct FsPathRequestState {
    u8 pad0[8];
    FsArchiveState *archive;
    u32 flags;
    u8 pad10[0x10];
    u32 fileId;
    u16 directoryId;
    u8 pad26[6];
    u32 parentDirId;
    u8 *pathBuffer;
    u32 pathBufferSize;
    u16 requiredLength;
    u16 resolvedDirectoryId;
    u8 pad3c[0xc];
    FsDirEntry d;
};
extern u8 gFsArchivePathSeparatorStorage[];
extern void FS_InitFile(FsPathRequestState *);
extern void FSi_SeekDirDirect(FsPathRequestState *, u32);
extern s32 FSi_TranslateCommand(FsPathRequestState *, u32);
extern void MI_CpuCopy8(void *, void *, u32);
static inline BOOL fl(FsPathRequestState *state, u32 flagMask) { switch (state->flags & flagMask) { default: return 1; case 0: return 0; } }
#pragma opt_propagation off
s32 FSi_GetPathCommand(FSFile *request) {
    FsPathRequestState *requestState = (FsPathRequestState *)request;
    FsArchiveState *archive = requestState->archive;
    FsPathRequestState scanState;
    u32 directoryId;
    u32 fileKey;
    u32 directoryIndex;
    u32 directoryCount;
    u32 off;
    u32 archiveNameLength;
    u32 walkDirectoryId;
    u32 pathLength;
    u32 writeEnd;
    u8 *pathBuffer;
    FS_InitFile(&scanState);
    scanState.archive = requestState->archive;
    if (fl(requestState, 0x20)) {
        directoryId = requestState->directoryId;
        fileKey = 0x10000;
    } else {
        fileKey = requestState->fileId;
        if (requestState->requiredLength != 0) {
            directoryId = requestState->resolvedDirectoryId;
        } else {
            directoryIndex = 0;
            directoryCount = 0;
            directoryId = 0x10000;
            do {
                FSi_SeekDirDirect(&scanState, directoryIndex);
                if (directoryIndex == 0) directoryCount = scanState.parentDirId;
                scanState.pathBuffer = (u8 *)&scanState.d;
                scanState.pathBufferSize = 1;
                if (FSi_TranslateCommand(&scanState, 3) == 0) {
                    for (;;) {
                        if (scanState.d.isDirectory == 0 && *(u32 *)&scanState.d.entryId == fileKey) {
                            directoryId = scanState.directoryId;
                            break;
                        }
                        if (FSi_TranslateCommand(&scanState, 3) != 0) break;
                    }
                }
                if (directoryId != 0x10000) break;
                directoryIndex++;
            } while (directoryIndex < directoryCount);
        }
    }
    if (directoryId == 0x10000) {
        requestState->requiredLength = 0;
        return 1;
    }
    if (requestState->requiredLength == 0) {
        u32 z = 0;
        u32 packedName = archive->packedName;
        if (packedName <= 0xff) pathLength = z + 1;
        else if (packedName <= 0xff00) pathLength = z + 2;
        else pathLength = z + 3;
        pathLength += 2;
        if (fileKey != 0x10000) pathLength += scanState.d.nameLength;
        walkDirectoryId = directoryId;
        if (directoryId != 0) {
            FSi_SeekDirDirect(&scanState, directoryId);
            do {
                FSi_SeekDirDirect(&scanState, scanState.parentDirId);
                scanState.pathBuffer = (u8 *)&scanState.d;
                scanState.pathBufferSize = 1;
                if (FSi_TranslateCommand(&scanState, 3) == 0) {
                    for (;;) {
                        if (scanState.d.isDirectory != 0 && scanState.d.entryId == walkDirectoryId) {
                            pathLength += scanState.d.nameLength + 1;
                            break;
                        }
                        if (FSi_TranslateCommand(&scanState, 3) != 0) break;
                    }
                }
                walkDirectoryId = scanState.directoryId;
            } while (walkDirectoryId != 0);
        }
        requestState->requiredLength = pathLength + 1;
        requestState->resolvedDirectoryId = directoryId;
    }
    pathBuffer = requestState->pathBuffer;
    if (pathBuffer == 0) return 0;
    writeEnd = requestState->requiredLength;
    if (requestState->pathBufferSize < writeEnd) return 1;
    off = 0;
    {
        u32 packedName = archive->packedName;
        if (packedName <= 0xff) archiveNameLength = 1;
        else if (packedName <= 0xff00) archiveNameLength = 2;
        else archiveNameLength = 3;
    }
    MI_CpuCopy8(archive, pathBuffer, archiveNameLength);
    MI_CpuCopy8(gFsArchivePathSeparatorStorage, pathBuffer + (off + archiveNameLength), 2);
    FSi_SeekDirDirect(&scanState, directoryId);
    if (fileKey != 0x10000) {
        u32 nameSize;
        scanState.pathBuffer = (u8 *)&scanState.d;
        scanState.pathBufferSize = 0;
        if (FSi_TranslateCommand(&scanState, 3) == 0) {
            for (;;) {
                if (scanState.d.isDirectory == 0 && *(u32 *)&scanState.d.entryId == fileKey) break;
                if (FSi_TranslateCommand(&scanState, 3) != 0) break;
            }
        }
        nameSize = scanState.d.nameLength + 1;
        MI_CpuCopy8(scanState.d.name, pathBuffer + writeEnd - nameSize, nameSize);
        writeEnd -= nameSize;
    } else {
        *(pathBuffer + writeEnd - 1) = 0;
        writeEnd -= 1;
    }
    if (directoryId != 0) {
        do {
            FSi_SeekDirDirect(&scanState, scanState.parentDirId);
            scanState.pathBuffer = (u8 *)&scanState.d;
            scanState.pathBufferSize = 0;
            pathBuffer[writeEnd - 1] = 0x2f;
            writeEnd -= 1;
            if (FSi_TranslateCommand(&scanState, 3) == 0) {
                for (;;) {
                    if (scanState.d.isDirectory != 0 && scanState.d.entryId == directoryId) {
                        directoryId = scanState.d.nameLength;
                        MI_CpuCopy8(scanState.d.name, pathBuffer + writeEnd - directoryId, directoryId);
                        writeEnd -= directoryId;
                        break;
                    }
                    if (FSi_TranslateCommand(&scanState, 3) != 0) break;
                }
            }
            directoryId = scanState.directoryId;
        } while (directoryId != 0);
    }
    return 0;
}
