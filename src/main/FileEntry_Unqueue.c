#pragma opt_strength_reduction off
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

extern u8 gFileEntryQueue[];

void FileEntry_Unqueue(Ent *e)
{
    s32 i = 0;
    goto cond;
body:
    if (gFileEntryQueue[i] == e->idx) {
        gFileEntryQueue[i] = 0xff;
        return;
    }
    i++;
cond:
    if (i < 0x60) goto body;
}
