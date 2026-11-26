#include "types.h"

typedef struct ClanPubEntryStorage { u8 pad[0x7c]; } ClanPubEntryStorage;
typedef struct ClanPubEntrySelectionView {
    u8 pad0[0x82];
    u8 entryCount;
    u8 selectedEntryIndex;
    u8 pad1[0xcc - 0x84];
    ClanPubEntryStorage entries[1];
} ClanPubEntrySelectionView;

ClanPubEntryStorage *ClanPub_GetSelectedEntry(ClanPubEntrySelectionView *window)
{
    if (window == 0) {
        return 0;
    }
    if (window->selectedEntryIndex >= window->entryCount) {
        return 0;
    }
    return &window->entries[window->selectedEntryIndex];
}
