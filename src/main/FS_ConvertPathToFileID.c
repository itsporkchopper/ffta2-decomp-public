#include "types.h"

typedef struct { u32 f[18]; } B;

extern void FS_InitFile(B *);
extern u32 FSi_FindPath(B *, u32, u32, u32);

BOOL FS_ConvertPathToFileID(u32 a, u32 b)
{
    B x;
    FS_InitFile(&x);
    return FSi_FindPath(&x, b, a, 0) != 0;
}
