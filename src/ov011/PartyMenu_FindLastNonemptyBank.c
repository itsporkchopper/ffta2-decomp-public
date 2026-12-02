#include "types.h"

typedef struct {
    void *p;
    u32 w4;
    u32 w8;
    u32 wc;
} Item;

typedef struct {
    Item item[0x90];
    u8 idx[0x90];
    s16 rowCount;
    s16 h992;
    s16 h994;
    s16 h996;
} PartyMenuBankedItemBankView;

typedef struct {
    s8 cur;
    s8 bankCount;
    u8 b2;
    u8 b3;
    u16 h4;
    u16 h6;
    PartyMenuBankedItemBankView banks[1];
} PartyMenuBankedItemStateView;

typedef struct {
    u8 pad0[0x218];
    PartyMenuBankedItemStateView *bankedItemState;
} PartyMenuBankedListWindowAccess;

#pragma opt_strength_reduction off
s32 PartyMenu_FindLastNonemptyBank(PartyMenuBankedListWindowAccess *self) {
    PartyMenuBankedItemStateView *bankedItemState = self->bankedItemState;
    s32 lastNonemptyBankIndex = -1;
    s32 i = 0;
    goto cond;
body:
    if (bankedItemState->banks[i].rowCount > 0) {
        lastNonemptyBankIndex = i;
    }
    i++;
cond:
    if (i < ((volatile PartyMenuBankedItemStateView *)bankedItemState)->bankCount) goto body;
    return lastNonemptyBankIndex;
}
