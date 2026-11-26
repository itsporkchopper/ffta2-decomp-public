#include "types.h"

void PartyMenu_SetEquipmentWindowParameters(u8 *self, u32 a, u32 b) {
    *(u32 *)(self + 0x90) = a;
    *(u32 *)(self + 0x94) = b;
}
