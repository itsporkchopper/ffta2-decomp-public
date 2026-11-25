#include "types.h"

typedef struct {
    u8 pad[0xa8];
    s32 b0 : 1;
    s32 alternateCloseResult : 1;
    s32 closed : 1;
} ClanPubCloseStatusAccess;
extern ClanPubCloseStatusAccess *gClanPubWindow;

u8 ClanPub_GetCloseStatus(void)
{
    ClanPubCloseStatusAccess *window = gClanPubWindow;
    if (window == 0) {
        return 1;
    }
    if (window->closed == 0) {
        return 0;
    }
    return window->alternateCloseResult ? 2 : 1;
}
