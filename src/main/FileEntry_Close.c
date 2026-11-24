#include "types.h"

typedef struct {
    s8 state;
    u8 f1;
    u8 idx;
    u8 type;
    u32 f4;
    u32 f8;
    u32 fc;
    u32 f10;
    u32 f14;
    u32 f18;
    u32 f1c;
} Ent;

extern void FileEntry_Unqueue(Ent *e);

void FileEntry_Close(Ent *e)
{
    FileEntry_Unqueue(e);
    e->state = 0;
}
