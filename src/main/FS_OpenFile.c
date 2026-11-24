#include "types.h"

typedef struct { u32 a, b; } S;

extern BOOL FS_ConvertPathToFileID(S *);
extern BOOL FS_OpenFileFast(u32, S);

BOOL FS_OpenFile(u32 o)
{
    S s;
    if (FS_ConvertPathToFileID(&s)) {
        if (FS_OpenFileFast(o, s)) {
            return 1;
        }
    }
    return 0;
}
