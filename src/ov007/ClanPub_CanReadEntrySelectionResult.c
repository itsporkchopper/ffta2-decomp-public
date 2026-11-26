#include "types.h"

extern u8 *gClanPubWindow;

u32 ClanPub_CanReadEntrySelectionResult(void)
{
    u32 state;
    if (gClanPubWindow == 0) {
        return 1;
    }
    state = gClanPubWindow[0x7c];
    switch (state) {
    case 3:
    case 0xe:
        return 1;
    }
    return 0;
}
