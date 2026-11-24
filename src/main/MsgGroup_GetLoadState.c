#include "types.h"
typedef struct { u8 pad[8]; u32 f8; u32 fc; u32 f10; u32 f14; u32 f18; u32 f1c; } E;
extern E gMsgGroups[];
extern s32 MsgGroup_FindIndex();
s32 MsgGroup_GetLoadState(s32 x)
{
    E *e = &gMsgGroups[MsgGroup_FindIndex((u16)(x * 1000))];
    if (e->f8 != 0 || e->f14 != 0) return 1;
    if (e->f8 == 0 && e->f10 == 0 && e->f14 == 0 && e->f1c == 0) return 0;
    return 2;
}
