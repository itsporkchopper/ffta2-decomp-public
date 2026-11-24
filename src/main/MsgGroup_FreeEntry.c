#include "types.h"
typedef struct { u32 f0, f4, f8, fc, f10, f14, f18, f1c; } E;
extern E gMsgGroups[];
extern void Mem_FreeThunk();
extern void FileEntry_Close();
void MsgGroup_FreeEntry(s32 i)
{
    E *e = &gMsgGroups[i];
    if (e->f10 != 0) {
        Mem_FreeThunk();
        e->f10 = 0;
    }
    e->fc = 0;
    if (e->f8 != 0) {
        FileEntry_Close();
        e->f8 = 0;
    }
    e->fc = 0;
    e->f0 = 0;
    if (e->f1c != 0) {
        Mem_FreeThunk();
        e->f1c = 0;
    }
    e->f18 = 0;
    if (e->f14 != 0) {
        FileEntry_Close();
        e->f14 = 0;
    }
    e->f18 = 0;
}
