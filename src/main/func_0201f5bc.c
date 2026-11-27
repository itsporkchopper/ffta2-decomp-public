#include "types.h"

extern u8 data_021261e4[];
extern u8 data_0212619c[];
extern u8 data_02126194;
extern u32 data_021276fc;
extern u8 data_02127634[];
extern u32 data_021276f4;
extern u8 data_02126e30[];

extern void FS_InitFile(u8 *p);
extern void func_0201f6a8(void);
extern u32 OS_GetLockID(void);
extern void FileEntry_ReadThreadMain(void);
extern void OS_CreateThread(u8 *a, void (*f)(void), u32 c, u8 *d, u32 e, u32 g);

void func_0201f5bc(void)
{
    FS_InitFile(data_021261e4);
    FS_InitFile(data_0212619c);
    data_02126194 = 0;
    func_0201f6a8();
    data_021276fc = OS_GetLockID();
    OS_CreateThread(data_02127634, FileEntry_ReadThreadMain, 0, data_02126e30 + 0x804, 0x800, 0x12);
    data_021276f4 = 1;
}
