#include "types.h"
extern void Battle_AreResourceAndActorQueuesEmpty(void);
s32 EventScript_OpWaitForResourceAndActorQueues(u8 *self, u8 *cmd) {
    *(void **)(self + 0x1c) = (void *)Battle_AreResourceAndActorQueuesEmpty;
    return 0x15;
}
