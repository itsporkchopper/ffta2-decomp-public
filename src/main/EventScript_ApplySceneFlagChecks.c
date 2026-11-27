#include "types.h"
typedef struct { u8 p0[0x37]; u8 f37; } G;
extern G gEventScriptState;
extern s32 SaveData_GetFlag(s32);
void EventScript_ApplySceneFlagChecks(void)
{
    gEventScriptState.f37 = 0;
    if (SaveData_GetFlag(0x61a) != 0) {
        gEventScriptState.f37 = 2;
        return;
    }
    if (SaveData_GetFlag(0x61b) != 0) {
        gEventScriptState.f37 = 1;
    }
}
