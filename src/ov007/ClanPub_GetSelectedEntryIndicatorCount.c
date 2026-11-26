#include "types.h"

typedef struct {
    u8 pad[0x7b];
    u8 f;
} ClanPubEntryIndicatorAccess;
typedef struct {
    u8 pad0[0x80];
    u8 b80, b81, b82, selectedEntryIndex;
    u8 pad1[0xcc - 0x84];
    ClanPubEntryIndicatorAccess entries[1];
} ClanPubSelectedEntryAccess;
extern ClanPubSelectedEntryAccess *gClanPubWindow;

u32 ClanPub_GetSelectedEntryIndicatorCount(void)
{
    ClanPubSelectedEntryAccess *window = gClanPubWindow;
    if (window == 0) {
        return 6;
    }
    return window->entries[window->selectedEntryIndex].pad[3];
}
