#include "types.h"
extern void *func_02094160(s32 a);
extern void UnitActor_QueueAnimationWaitByUnit(void);
s32 func_0209faa4(u8 *self, u8 *cmd) {
    void *p = func_02094160(cmd[2]);
    UnitActor_QueueAnimationWaitByUnit();
    *(void **)(self + 8) = p;
    return 0x1c;
}
