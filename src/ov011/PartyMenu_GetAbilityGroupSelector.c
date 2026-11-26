#include "types.h"

typedef struct {
    u8 pad0[0x204];
    u32 requestArgument0;
    u32 abilityListMode;
} PartyMenuAbilitySelectorAccess;

extern u8 *PartyMenu_GetSelectedEntry(PartyMenuAbilitySelectorAccess *);
extern u32 Unit_GetProperty(u8 *, s32);

u8 PartyMenu_GetAbilityGroupSelector(PartyMenuAbilitySelectorAccess *self) {
    u8 *unit = PartyMenu_GetSelectedEntry(self);
    u8 groupSelector = 0;
    switch (self->abilityListMode - 0x60) {
    case 0:
        groupSelector = Unit_GetProperty(unit, 0xa);
        break;
    case 1:
        groupSelector = Unit_GetProperty(unit, 0xb);
        break;
    case 2:
        groupSelector = 0x56;
        break;
    case 5:
        groupSelector = self->requestArgument0;
        break;
    }
    return groupSelector;
}
