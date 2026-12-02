#include "fs_default_commands.h"
typedef struct FsArchiveState FsArchiveState;
typedef struct FsFileState FsFileState;
struct FsArchiveState { u8 pad0[0xc]; u8 asyncEndQueue[0x10]; u32 flags; u8 pad20[0x34]; s32 (*archiveProc)(FsFileState *, u32); u32 procCommandMask; };
struct FsFileState { u8 pad0[8]; FsArchiveState *archive; u32 flags; u32 command; s32 res; };
const FsDefaultCommandHandler gFsDefaultCommandHandlers[9] = {
    FSi_ReadFileCommand,
    FSi_WriteFileCommand,
    FSi_SeekDirCommand,
    FSi_ReadDirCommand,
    FSi_FindPathCommand,
    FSi_GetPathCommand,
    FSi_OpenFileFastCommand,
    FSi_OpenFileDirectCommand,
    FSi_CloseFileCommand,
};
extern u32 OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(u32);
extern void OS_SleepThread(void *);
extern void FSi_ReleaseCommand(FsFileState *, s32);
static inline BOOL fa(FsFileState *o) { switch (o->flags & 4) { default: return 1; case 0: return 0; } }
static inline BOOL fa2(FsFileState *o) { return (((volatile FsFileState *)o)->flags & 4) != 0; }
static inline BOOL fb(FsArchiveState *p) { switch (p->flags & 0x200) { default: return 1; case 0: return 0; } }
s32 FSi_TranslateCommand(FsFileState *file, u32 command) {
    s32 result;
    FsArchiveState *archive = file->archive;
    u32 commandBit = 1 << command;
    if (fa(file)) archive->flags |= 0x200;
    else archive->flags |= 0x100;
    if (archive->procCommandMask & commandBit) {
        result = archive->archiveProc(file, command);
        switch (result) {
        case 0: case 1: case 4:
            file->res = result;
            break;
        case 8:
            archive->procCommandMask &= ~commandBit;
            result = 7;
            break;
        default:
            break;
        }
    } else {
        result = 7;
    }
    if (result == 7) result = gFsDefaultCommandHandlers[command]((FSFile *)file);
    if (result == 6) {
        if (fa(file)) {
            u32 irq = OS_DisableInterrupts();
            if (fb(archive)) {
                do {
                    OS_SleepThread(archive->asyncEndQueue);
                } while (fb(archive));
            }
            result = file->res;
            OS_RestoreInterrupts(irq);
        }
    } else {
        if (!fa2(file)) {
            archive->flags &= ~0x100;
            FSi_ReleaseCommand(file, result);
        } else {
            archive->flags &= ~0x200;
            file->res = result;
        }
    }
    return result;
}
