#include "types.h"

typedef struct {
    u8 pad[0x7b];
    u8 f;
} E;
typedef struct {
    u8 pad0[0x80];
    u8 b80, b81, b82, b83;
    u8 pad1[0xcc - 0x84];
    E e[1];
} S;
extern S *gClanPubWindow;

u32 ClanPub_GetSelectedEntryIndicatorCount(void)
{
    S *p = gClanPubWindow;
    if (p == 0) {
        return 6;
    }
    return p->e[p->b83].pad[3];
}
