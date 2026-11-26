#include "types.h"

typedef struct {
    u8 pad[0x990];
    s16 h990;
    s16 cur;
    s16 h994;
    s16 h996;
} PartyMenuBankRecordAccess;

typedef struct {
    s8 selectedBankIndex;
    volatile s8 bankCount;
    u8 pad[6];
    PartyMenuBankRecordAccess banks[8];
} PartyMenuBankSelectionStateAccess;

typedef struct { u8 pad[0x218]; PartyMenuBankSelectionStateAccess *bankState; } PartyMenuBankWindowAccess;

extern s32 PartyMenu_SelectBank(PartyMenuBankWindowAccess *, s32);

s32 PartyMenu_AdvanceBankSelection(PartyMenuBankWindowAccess *window)
{
    PartyMenuBankSelectionStateAccess *bankState = window->bankState;
    s32 start = bankState->selectedBankIndex;
    s32 i = start;
    do {
        i = (i + 1) % bankState->bankCount;
        if (i == start) {
            break;
        }
    } while (bankState->banks[i].h990 == 0);
    return PartyMenu_SelectBank(window, i);
}
