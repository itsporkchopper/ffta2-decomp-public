#include "types.h"
typedef struct { u8 a; u8 pad[7]; u8 b[5]; } E;
extern E *Auction_GetAssignmentGroupData(u32 i);
u32 Auction_GetAssignmentGroupIndex(u32 v)
{
    s32 i = 0;
    goto cond;
body:
    {
        E *e = Auction_GetAssignmentGroupData(i);
        if (e->a != 0 && e->a == v) return i;
        if (e->b[0] != 0 && e->b[0] == v) return i;
        if (e->b[1] != 0 && e->b[1] == v) return i;
        if (e->b[2] != 0 && e->b[2] == v) return i;
        if (e->b[3] != 0 && e->b[3] == v) return i;
        if (e->b[4] != 0 && e->b[4] == v) return i;
    }
    i++;
cond:
    if (i < 8) goto body;
    return 0;
}
