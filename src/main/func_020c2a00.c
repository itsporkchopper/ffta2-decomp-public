#include "types.h"
extern s32 ScriptBuiltin_DispatchGameDataOperations(void *, s32);
s32 func_020c2a00(void *s, s32 msg)
{
    switch (msg) {
    case 5:
    case 6:
        return 2;
    }
    return ScriptBuiltin_DispatchGameDataOperations(s, msg);
}
