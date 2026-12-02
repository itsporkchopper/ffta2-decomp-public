#include "event_script_opcode.h"
extern void SaveData_UpdateTileFlagRectangle(s32 tileFlagField, s32 setNotClear, s32 flagValue, s32 x0, s32 y0, s32 x1, s32 y1);
s32 EventScript_OpUpdateSavedTileFlagRectangle(EventScriptContext *self, u8 *command) {
    u8 tileFlagField;
    u8 setNotClear;
    u8 flagValue;
    u8 x0;
    u8 y0;
    u8 x1;
    u8 y1;
    y0 = (command[3] >> 4) & 0xf;
    x1 = command[4] & 0xf;
    y1 = (command[4] >> 4) & 0xf;
    tileFlagField = (command[2] >> 1) & 1;
    setNotClear = command[2] & 1;
    flagValue = (command[2] >> 2) & 7;
    x0 = command[3] & 0xf;
    SaveData_UpdateTileFlagRectangle(tileFlagField, setNotClear, flagValue, x0, y0, x1, y1);
    return 0x10;
}
