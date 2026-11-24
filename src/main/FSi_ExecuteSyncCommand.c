#include "types.h"
typedef struct O O;
struct O { u8 pad0[8]; void *archive; u32 flags; u32 command; u32 result; };
extern s32 FSi_TranslateCommand(O *, u32);
extern void FSi_ReleaseCommand(O *, s32);
extern O *FSi_NextCommand(void *);
extern void FSi_ExecuteAsyncCommand(O *);
BOOL FSi_ExecuteSyncCommand(O *file) {
    s32 result = FSi_TranslateCommand(file, file->command);
    O *nextFile;
    FSi_ReleaseCommand(file, result);
    nextFile = FSi_NextCommand(file->archive);
    if (nextFile != 0) FSi_ExecuteAsyncCommand(nextFile);
    return file->result == 0;
}
