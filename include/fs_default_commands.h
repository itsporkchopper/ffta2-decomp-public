#ifndef FS_DEFAULT_COMMANDS_H
#define FS_DEFAULT_COMMANDS_H

#include "types.h"

typedef struct FSFile FSFile;
typedef s32 (*FsDefaultCommandHandler)(FSFile *);

s32 FSi_ReadFileCommand(FSFile *file);
s32 FSi_WriteFileCommand(FSFile *file);
s32 FSi_SeekDirCommand(FSFile *file);
s32 FSi_ReadDirCommand(FSFile *file);
s32 FSi_FindPathCommand(FSFile *file);
s32 FSi_GetPathCommand(FSFile *file);
s32 FSi_OpenFileFastCommand(FSFile *file);
s32 FSi_OpenFileDirectCommand(FSFile *file);
s32 FSi_CloseFileCommand(FSFile *file);

#endif
