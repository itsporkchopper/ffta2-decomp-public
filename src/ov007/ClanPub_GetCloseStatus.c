#include "types.h"

typedef struct {
    u8 pad[0xa8];
    s32 b0 : 1;
    s32 b1 : 1;
    s32 b2 : 1;
} S;
extern S *gClanPubWindow;

u8 ClanPub_GetCloseStatus(void)
{
    S *p = gClanPubWindow;
    if (p == 0) {
        return 1;
    }
    if (p->b2 == 0) {
        return 0;
    }
    return p->b1 ? 2 : 1;
}
