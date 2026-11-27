#include "types.h"
extern void StaffRoll_SetReturnToTitle(s32 a);
s32 EventScript_OpSetStaffRollReturnToTitle(void) {
    StaffRoll_SetReturnToTitle(1);
    return 0x10;
}
