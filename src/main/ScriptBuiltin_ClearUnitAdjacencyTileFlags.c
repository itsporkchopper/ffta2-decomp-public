#include "types.h"
extern void Battle_ClearUnitAdjacencyTileFlags(void);
s32 ScriptBuiltin_ClearUnitAdjacencyTileFlags(void)
{
    Battle_ClearUnitAdjacencyTileFlags();
    return 2;
}
