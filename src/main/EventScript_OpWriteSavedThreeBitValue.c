#include "event_script_opcode.h"
extern void MenuWidget_SetSavedEntryResultCode(u32 a, u32 b);
s32 EventScript_OpWriteSavedThreeBitValue(EventScriptContext *s, u8 *a) {
    MenuWidget_SetSavedEntryResultCode((u16)(a[2] | (a[3] << 8)), a[4]);
    return 0x10;
}
