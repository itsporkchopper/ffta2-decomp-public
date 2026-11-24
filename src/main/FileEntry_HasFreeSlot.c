#include "types.h"

typedef struct {
    s8 state;
    u8 pad[0x1f];
} Ent;
extern Ent gFileEntries[];

u32 FileEntry_HasFreeSlot(void)
{
    s32 i;
    Ent *e;
    e = gFileEntries;
    i = 0x5f;
    goto cond;
body:
    if (e->state == 0) {
        return 1;
    }
    i--;
    e++;
cond:
    if (i >= 0) goto body;
    return 0;
}
