#include "types.h"
extern void *Unit_ResolveSelector(s32 a);
extern void UnitActor_QueueAnimationWaitByUnit(void);
s32 func_0209faa4(u8 *self, u8 *cmd) {
    void *p = Unit_ResolveSelector(cmd[2]);
    UnitActor_QueueAnimationWaitByUnit();
    *(void **)(self + 8) = p;
    return 0x1c;
}
