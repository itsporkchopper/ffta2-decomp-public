#include "types.h"

typedef struct {
    u32 w0;
    u16 h4;
    u16 helpContentKey;
    u32 w8;
    s32 pad : 9;
    s32 f9 : 1;
    s32 f10 : 1;
    s32 pad2 : 3;
    s32 f14 : 1;
    s32 f15 : 1;
    s32 f16 : 1;
} PartyMenuHelpEntryAccess;

typedef struct {
    u8 pad0[0x6c];
    s32 *selectedEntryRecord;
    u8 pad70[0x5ec - 0x70];
    u16 viewCode;
} PartyMenuHelpContextAccess;

extern s32 Unit_GetProperty(s32, s32);
extern s32 UnitData_GetProperty(s32, s32, s32);

u16 PartyMenu_ResolveHelpContentKey(PartyMenuHelpContextAccess *self, s32 selectionCode, u32 c) {
    u16 helpContentKey = 0xffff;
    switch (self->viewCode) {
    case 1:
        helpContentKey = Unit_GetProperty(*self->selectedEntryRecord, 0xd);
        break;
    case 2:
    case 3:
    case 20:
        if (selectionCode == 0x1c) {
            if (self->viewCode == 3) {
                helpContentKey = 0xcb9f;
            } else {
                helpContentKey = 0xc360;
            }
        } else {
            helpContentKey = ((u16 *)Unit_GetProperty(*self->selectedEntryRecord, 0x25))[selectionCode - 0x17] + 0x9858;
        }
        break;
    case 4:
    case 5:
        switch (selectionCode - 0x60) {
        case 0:
            helpContentKey = (u8)Unit_GetProperty(*self->selectedEntryRecord, 0xa) + 0x7530;
            break;
        case 1:
            helpContentKey = (u8)Unit_GetProperty(*self->selectedEntryRecord, 0xb) + 0x7530;
            break;
        case 2:
            helpContentKey = 0x7586;
            break;
        case 3: {
            u16 abilityId = Unit_GetProperty(*self->selectedEntryRecord, 0x28);
            if (abilityId == 0) {
                helpContentKey = abilityId + 0x7530;
            } else {
                helpContentKey = abilityId + 0x7918;
            }
            break;
        }
        case 4: {
            u16 abilityId = Unit_GetProperty(*self->selectedEntryRecord, 0x29);
            if (abilityId == 0) {
                helpContentKey = abilityId + 0x7530;
            } else {
                helpContentKey = abilityId + 0x7918;
            }
            break;
        }
        }
        break;
    case 16:
        if (c == 0) {
            helpContentKey = 0xcba3;
        } else {
            helpContentKey = c + 0x7918;
        }
        break;
    case 13:
    case 15:
        helpContentKey = c + 0x7918;
        break;
    case 17:
        if (c == 0) {
            helpContentKey = 0xcba3;
        } else {
            helpContentKey = c + 0x7530;
        }
        break;
    case 9:
        helpContentKey = selectionCode + 0xa028;
        break;
    case 6: {
        PartyMenuHelpEntryAccess *helpEntry = (PartyMenuHelpEntryAccess *)c;
        if (helpEntry->f9 || helpEntry->f10) {
            helpContentKey = UnitData_GetProperty((u8)Unit_GetProperty(*self->selectedEntryRecord, 4), (u8)helpEntry->h4, 0x4e);
        } else if (helpEntry->f14) {
            helpContentKey = 0xcb28;
        } else if (helpEntry->f15) {
            helpContentKey = 0xcb9b;
        } else if (helpEntry->f16) {
            helpContentKey = 0xcb9c;
        } else {
            helpContentKey = helpEntry->helpContentKey;
        }
        break;
    }
    }
    return helpContentKey;
}
