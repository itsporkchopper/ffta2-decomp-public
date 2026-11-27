#include "types.h"
typedef struct { u8 p0[0x37]; u8 f37; } G;
extern G gEventScriptState;
typedef struct { u8 p0[0x10]; u8 f10; } Q;
extern s32 SaveData_GetFlag(s32);
extern Q *SaveData_GetSceneLoadParameters(void);
extern s32 Battle_CountUnitMatches(s32, s32, s32, s32);
s32 EventScript_ApplySceneUnitCountAndFlagChecks(s32 a)
{
    u32 t;
    Q *q = SaveData_GetSceneLoadParameters();
    t = 0;
    if (q != 0) t = q->f10;
    gEventScriptState.f37 = 0;
    if (SaveData_GetFlag(0x61a) != 0 || Battle_CountUnitMatches(1, 1, 1, 1) <= 0) {
        gEventScriptState.f37 = 2;
        return 0x10;
    }
    switch (t) {
    case 0:
    case 8:
        if (Battle_CountUnitMatches(2, 1, 1, 1) <= 0) {
            gEventScriptState.f37 = 1;
            return 0x10;
        }
        break;
    case 1:
    case 10:
        if (Battle_CountUnitMatches(8, 1, 1, 1) <= 0) {
            gEventScriptState.f37 = 1;
            return 0x10;
        }
        break;
    case 2: case 3: case 4: case 5: case 6: case 7: case 9:
        break;
    default:
        goto ret;
    }
    if (SaveData_GetFlag(0x61b) != 0) {
        gEventScriptState.f37 = 1;
        return 0x10;
    }
ret:
    return a;
}
