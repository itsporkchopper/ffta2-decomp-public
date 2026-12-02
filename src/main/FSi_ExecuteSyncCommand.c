#include "types.h"
typedef struct FsFileState FsFileState;
struct FsFileState { u8 pad0[8]; void *archive; u32 flags; u32 command; u32 result; };
extern s32 FSi_TranslateCommand(FsFileState *, u32);
extern void FSi_ReleaseCommand(FsFileState *, s32);
extern FsFileState *FSi_NextCommand(void *);
extern void FSi_ExecuteAsyncCommand(FsFileState *);
BOOL FSi_ExecuteSyncCommand(FsFileState *file) {
    s32 result = FSi_TranslateCommand(file, file->command);
    FsFileState *nextFile;
    FSi_ReleaseCommand(file, result);
    nextFile = FSi_NextCommand(file->archive);
    if (nextFile != 0) FSi_ExecuteAsyncCommand(nextFile);
    return file->result == 0;
}
