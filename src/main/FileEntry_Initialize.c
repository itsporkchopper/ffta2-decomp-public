#include "types.h"

extern u8 gFileEntryBlockingFile[];
extern u8 gFileEntryArchiveFile[];
extern u8 data_02126194;
extern u32 data_021276fc;
extern u8 gFileEntryReadThread[];
extern u32 gFileEntryReadThreadEnabled;
extern u8 data_02126e30[];

extern void FS_InitFile(u8 *p);
extern void FileEntry_LoadIndicesAndResetSlots(void);
extern u32 OS_GetLockID(void);
extern void FileEntry_ReadThreadMain(void);
extern void OS_CreateThread(u8 *a, void (*f)(void), u32 c, u8 *d, u32 e, u32 g);

void FileEntry_Initialize(void)
{
    FS_InitFile(gFileEntryBlockingFile);
    FS_InitFile(gFileEntryArchiveFile);
    data_02126194 = 0;
    FileEntry_LoadIndicesAndResetSlots();
    data_021276fc = OS_GetLockID();
    OS_CreateThread(gFileEntryReadThread, FileEntry_ReadThreadMain, 0, data_02126e30 + 0x804, 0x800, 0x12);
    gFileEntryReadThreadEnabled = 1;
}
