#include "types.h"

typedef struct { void *a; u32 b; } S;
typedef struct { u8 pad[0x18]; u32 f18; } B;

extern u8 gFsRomArchive[];

S FS_GetOverlayFileID(B *b)
{
    S s;
    s.a = gFsRomArchive;
    s.b = b->f18;
    return s;
}
