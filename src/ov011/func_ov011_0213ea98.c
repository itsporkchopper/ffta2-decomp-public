#include "types.h"

extern s32 PartyMenu_HandleUnitCycleInput(void *, u32, s32);

s32 func_ov011_0213ea98(void *self, u32 keys) {
    return PartyMenu_HandleUnitCycleInput(self, keys, 1);
}
