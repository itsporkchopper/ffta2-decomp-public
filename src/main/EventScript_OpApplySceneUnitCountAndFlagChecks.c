#include "types.h"
extern void EventScript_ApplySceneUnitCountAndFlagChecks(s32 a);
s32 EventScript_OpApplySceneUnitCountAndFlagChecks(u8 *self, u8 *cmd) {
    EventScript_ApplySceneUnitCountAndFlagChecks(0);
    return 0x10;
}
