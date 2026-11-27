#include "types.h"

extern u8 gFileEntryBlockingFile[];
extern u8 gFileEntryArchiveFile[];
extern u8 gFileEntryReadThreadStateAndPathHashSize;
extern u32 gFileEntryReadThreadLockIdStorage;
extern u8 gFileEntryReadThread[];
extern u32 gFileEntryReadThreadEnabled;
extern u8 gFileEntryPackedPathIndexBuffer[];

extern void FS_InitFile(u8 *p);
extern void FileEntry_LoadIndicesAndResetSlots(void);
extern u32 OS_GetLockID(void);
extern void FileEntry_ReadThreadMain(void);
extern void OS_CreateThread(u8 *a, void (*f)(void), u32 c, u8 *d, u32 e, u32 g);

void FileEntry_Initialize(void)
{
    FS_InitFile(gFileEntryBlockingFile);
    FS_InitFile(gFileEntryArchiveFile);
    gFileEntryReadThreadStateAndPathHashSize = 0;
    FileEntry_LoadIndicesAndResetSlots();
    gFileEntryReadThreadLockIdStorage = OS_GetLockID();
    OS_CreateThread(gFileEntryReadThread, FileEntry_ReadThreadMain, 0, gFileEntryPackedPathIndexBuffer + 0x804, 0x800, 0x12);
    gFileEntryReadThreadEnabled = 1;
}
