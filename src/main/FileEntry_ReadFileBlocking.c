#include "types.h"

extern u8 data_021261e4[];
extern void FS_OpenFile(u8 *s, u32 v);
extern void FS_ReadFile(u8 *s, u32 a, u32 b);
extern void FS_CloseFile(u8 *s);

void FileEntry_ReadFileBlocking(u32 v, u32 a, u32 b)
{
    FS_OpenFile(data_021261e4, v);
    FS_ReadFile(data_021261e4, a, b);
    FS_CloseFile(data_021261e4);
}
