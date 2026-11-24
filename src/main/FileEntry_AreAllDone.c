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

extern Ent gFileEntries[];
extern u32 FileEntry_IsDone(Ent *e);

u32 FileEntry_AreAllDone(void)
{
    s32 i;
    Ent *e;
    e = gFileEntries;
    i = 0x5f;
    goto cond;
body:
    if (e->state != 0) {
        if (FileEntry_IsDone(e) == 0) {
            return 0;
        }
    }
    i--;
    e++;
cond:
    if (i >= 0) goto body;
    return 1;
}
