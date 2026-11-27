#include "types.h"
extern void func_02090640(void);
extern void func_02090550(s32 a);
s32 ScriptBuiltin_ClearTileHighlights(void)
{
    func_02090640();
    func_02090550(0);
    return 2;
}
