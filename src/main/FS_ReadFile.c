#include "types.h"

extern s32 FSi_ReadFileCore(u32, u32, u32, u32);

s32 FS_ReadFile(u32 file, u32 destination, u32 length)
{
    return FSi_ReadFileCore(file, destination, length, 0);
}
