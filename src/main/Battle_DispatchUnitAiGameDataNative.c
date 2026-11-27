#include "types.h"
extern s32 ScriptBuiltin_DispatchGameDataOperations(void *, s32);
s32 Battle_DispatchUnitAiGameDataNative(void *s, s32 msg)
{
    switch (msg) {
    case 5:
    case 6:
        return 2;
    }
    return ScriptBuiltin_DispatchGameDataOperations(s, msg);
}
