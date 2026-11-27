#include "types.h"
extern void Unit_AssignUnusedSelector(u32 a, u32 b);
extern void func_020976a0(u32 a);
s32 EventScript_OpAssignOrClearUnitSelector(u8 *self, u8 *p) {
    u32 b = p[3];
    u32 a = p[2];
    if (b != 0) Unit_AssignUnusedSelector(a, b);
    else func_020976a0(a);
    return 0x10;
}
