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

extern void FileEntry_Enqueue(Ent *e);

void FileEntry_StartReadRange(Ent *e, u32 a, u32 b, u32 c)
{
    e->f10 = a;
    e->f14 = b;
    e->f18 = c;
    e->state = 2;
    FileEntry_Enqueue(e);
}
