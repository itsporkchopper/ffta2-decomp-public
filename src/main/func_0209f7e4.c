#include "types.h"
extern void Battle_AreResourceAndActorQueuesEmpty(void);
s32 func_0209f7e4(u8 *self, u8 *cmd) {
    *(void **)(self + 0x1c) = (void *)Battle_AreResourceAndActorQueuesEmpty;
    return 0x15;
}
