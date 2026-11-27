#include "types.h"
extern void EventScript_ResetActorVisibility(void);
s32 EventScript_OpShowAllActorsOpaque(u8 *self, u8 *cmd) {
    EventScript_ResetActorVisibility();
    return 0x10;
}
