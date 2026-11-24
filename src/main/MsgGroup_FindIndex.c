#include "types.h"
typedef struct { u16 v; u8 pad[30]; } E;
extern E gMsgGroupBaseMessageIds[];
s32 MsgGroup_FindIndex(u32 x)
{
    s32 i = 0;
    goto cond;
body:
    {
        s32 b = gMsgGroupBaseMessageIds[i].v;
        if (x >= b && (s32)x < b + 1000) return i;
    }
    i++;
cond:
    if ((u32)i < 0x2f) goto body;
    return 0;
}
