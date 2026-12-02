#include "types.h"
extern s32 Msg_LoadGroup(u32, u32, u32);
extern s32 MsgGroup_GetLoadState(u32);
void Battle_LoadCommandMessageGroupAndWait(u32 *yieldContext)
{
    u32 one = 1;
    u32 c = one;
    u32 groupNumber = 0x2f;
    u32 heapId = 5;
    goto cond;
body:
    ((void (*)(u32))yieldContext[3])(one);
cond:
    if (Msg_LoadGroup(heapId, groupNumber, c) == 0) goto body;
    c = 1;
    groupNumber = 0x2f;
    for (;;) {
        if (MsgGroup_GetLoadState(groupNumber) == 2) return;
        ((void (*)(u32))yieldContext[3])(c);
    }
}
