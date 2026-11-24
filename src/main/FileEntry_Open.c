#include "types.h"

extern void *FileEntry_Alloc(u32 a, u32 b);

void *FileEntry_Open(u32 a)
{
    return FileEntry_Alloc(a, 0);
}
