#pragma opt_strength_reduction off
#include "types.h"

typedef struct {
    s8 state;
    s8 f1;
    u8 idx;
    u8 type;
} Ent;
extern u8 gFileEntryQueue[];

void FileEntry_Enqueue(Ent *e)
{
    s32 i = 0;
    if (e->f1 == 0) {
        goto c1;
    b1:
        if (gFileEntryQueue[i] == 0xff) goto d1;
        i++;
    c1:
        if (i < 0x10) goto b1;
    d1:
        if (i == 0x60) {
            e->f1 = 1;
        }
    }
    if (e->f1 == 1) {
        i = 0x10;
        goto c2;
    b2:
        if (gFileEntryQueue[i] == 0xff) goto d2;
        i++;
    c2:
        if (i < 0x60) goto b2;
    d2: ;
    }
    gFileEntryQueue[i] = e->idx;
}
