#include "types.h"

extern s32 FSi_ReadFileCore(u32, u32, u32, u32);

s32 FS_ReadFile(u32 a, u32 b, u32 c)
{
    return FSi_ReadFileCore(a, b, c, 0);
}
