#include "types.h"
extern s32 Msg_LoadGroup(u32, u32, u32);
extern s32 MsgGroup_GetLoadState(u32);
void Battle_LoadCommandMessageGroupAndWait(u32 *p)
{
    u32 one = 1;
    u32 c = one;
    u32 b = 0x2f;
    u32 a = 5;
    goto cond;
body:
    ((void (*)(u32))p[3])(one);
cond:
    if (Msg_LoadGroup(a, b, c) == 0) goto body;
    c = 1;
    b = 0x2f;
    for (;;) {
        if (MsgGroup_GetLoadState(b) == 2) return;
        ((void (*)(u32))p[3])(c);
    }
}
