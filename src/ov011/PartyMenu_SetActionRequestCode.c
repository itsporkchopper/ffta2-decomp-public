#include "types.h"

void PartyMenu_SetActionRequestCode(u8 *self, u16 v) {
    *(u16 *)(self + 0x8c) = v;
}
