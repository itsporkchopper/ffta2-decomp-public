#include "types.h"
typedef struct { u8 pad[0xc]; void (*yield)(s32); } T;
extern const char gBattleLowScriptPathFmt[];
extern void OS_SPrintf(char *, const char *, s32);
extern void *File_OpenForRead(char *, u32 *, T *);
extern void FileEntry_StartRead(void *, u32, u32);
extern s32 FileEntry_IsDone(void *);
extern void FileEntry_Close(void *);
u32 BattleScript_LoadLowScriptBlocking(s32 scriptId, u32 (*allocate)(u32), T *yieldTask)
{
    u32 fileSize;
    char pathBuffer[0x104];
    void *fileHandle;
    u32 buffer;
    OS_SPrintf(pathBuffer, gBattleLowScriptPathFmt, scriptId);
    fileHandle = File_OpenForRead(pathBuffer, &fileSize, yieldTask);
    if (fileHandle == 0) return 0;
    buffer = allocate(fileSize);
    FileEntry_StartRead(fileHandle, buffer, fileSize);
    do {
        yieldTask->yield(1);
    } while (FileEntry_IsDone(fileHandle) == 0);
    yieldTask->yield(1);
    FileEntry_Close(fileHandle);
    return buffer;
}
