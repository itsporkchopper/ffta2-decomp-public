#include "types.h"

typedef struct {
    u8 pad0[0x204];
    u32 w204;
    u32 w208;
} Self;

extern u8 *PartyMenu_GetSelectedEntry(Self *);
extern u32 Unit_GetProperty(u8 *, s32);

u8 PartyMenu_GetAbilityGroupSelector(Self *self) {
    u8 *o = PartyMenu_GetSelectedEntry(self);
    u8 r = 0;
    switch (self->w208 - 0x60) {
    case 0:
        r = Unit_GetProperty(o, 0xa);
        break;
    case 1:
        r = Unit_GetProperty(o, 0xb);
        break;
    case 2:
        r = 0x56;
        break;
    case 5:
        r = self->w204;
        break;
    }
    return r;
}
