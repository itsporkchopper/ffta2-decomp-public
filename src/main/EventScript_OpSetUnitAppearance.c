#include "event_script_opcode.h"
extern s32 Unit_ResolveSelector(u32 a);
extern void EventScript_SetUnitAppearance(s32 a, u32 b, u32 c, u32 d);
extern void EventScript_CreateUnitAppearanceTask(u8 *a, u32 b, u32 c, u32 d, u32 e, u32 f);
s32 EventScript_OpSetUnitAppearance(EventScriptContext *opcodeContext, u8 *p) {
    u8 *self = (u8 *)opcodeContext;
    s32 r = Unit_ResolveSelector(p[2]);
    u32 s6, s3, s4, s5;
    if (r == 0) return 0x10;
    s3 = p[3];
    s6 = p[6];
    s4 = p[4];
    s5 = p[5];

    if (s6 == 0) {
        EventScript_SetUnitAppearance(r, s3, s5, s4);
        return 0x10;
    }
    EventScript_CreateUnitAppearanceTask(self, r, s3, s4, s5, s6);
    return 0x13;
}
