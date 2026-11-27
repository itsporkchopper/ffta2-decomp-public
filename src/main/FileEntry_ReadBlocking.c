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
extern void CallbackQueue_WaitForVBlanks(u32 a);
extern u32 FileEntry_IsDone(Ent *e);

void FileEntry_ReadBlocking(Ent *e, u32 a, u32 b)
{
    e->f10 = a;
    e->f14 = 0;
    e->f18 = b;
    e->state = 2;
    FileEntry_Enqueue(e);
    do {
        CallbackQueue_WaitForVBlanks(1);
    } while (FileEntry_IsDone(e) != 1);
}
