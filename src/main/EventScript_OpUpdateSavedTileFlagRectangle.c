#include "event_script_opcode.h"
extern void SaveData_UpdateTileFlagRectangle(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g);
s32 EventScript_OpUpdateSavedTileFlagRectangle(EventScriptContext *self, u8 *p) {
    u8 a1;
    u8 a2;
    u8 a3;
    u8 a4;
    u8 a5;
    u8 a6;
    u8 a7;
    a5 = (p[3] >> 4) & 0xf;
    a6 = p[4] & 0xf;
    a7 = (p[4] >> 4) & 0xf;
    a1 = (p[2] >> 1) & 1;
    a2 = p[2] & 1;
    a3 = (p[2] >> 2) & 7;
    a4 = p[3] & 0xf;
    SaveData_UpdateTileFlagRectangle(a1, a2, a3, a4, a5, a6, a7);
    return 0x10;
}
