#include "types.h"
extern void Battle_AreResourceAndActorQueuesEmpty(void);
s32 EventScript_OpDeferFilteredBattleUnitRemovalUntilQueuesEmpty(u8 *self, u8 *p) {
    *(void **)(self + 0x1c) = (void *)Battle_AreResourceAndActorQueuesEmpty;
    *(s32 *)(self + 8) = 1;
    self[0xc] = p[2];
    return 0x1e;
}
