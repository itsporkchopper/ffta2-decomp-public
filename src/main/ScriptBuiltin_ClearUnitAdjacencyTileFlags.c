#include "types.h"
extern void Battle_ClearUnitAdjacencyTileFlags(void);
s32 ScriptBuiltin_ClearUnitAdjacencyTileFlags(void *vmContext, u32 functionId)
{
    Battle_ClearUnitAdjacencyTileFlags();
    return 2;
}
