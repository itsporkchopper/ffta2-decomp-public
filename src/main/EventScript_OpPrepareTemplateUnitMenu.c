#include "types.h"
extern void EventScript_SetMenuUnitTemplateIndex(s32 a);
extern void EventScript_SetPartyMenuRosterCopyComplete(s32 a);
extern void func_0208ac20(s32 a);
s32 EventScript_OpPrepareTemplateUnitMenu(u8 *self, u8 *cmd) {
    EventScript_SetMenuUnitTemplateIndex(cmd[3]);
    EventScript_SetPartyMenuRosterCopyComplete(0);
    func_0208ac20(1);
    return 0x10;
}
