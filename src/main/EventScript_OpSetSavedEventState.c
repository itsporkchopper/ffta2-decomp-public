#include "types.h"
extern void EventScript_SetSavedEventState(u16 a);
s32 EventScript_OpSetSavedEventState(u32 a, u8 *p) {
    EventScript_SetSavedEventState(p[2] | (p[3] << 8));
    return 0x10;
}
