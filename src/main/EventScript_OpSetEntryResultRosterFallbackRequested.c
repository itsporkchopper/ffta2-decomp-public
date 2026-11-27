#include "types.h"
extern void EventScript_SetEntryResultRosterFallbackRequested(s32 a);
s32 EventScript_OpSetEntryResultRosterFallbackRequested(u8 *self, u8 *cmd) {
    EventScript_SetEntryResultRosterFallbackRequested(cmd[2] != 0);
    return 0x10;
}
