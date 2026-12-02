#include "battle_action.h"

s8 Array_ReadSignedByteGridCell(UnitAiRuntime *aiContext, s8 *buf, u32 x, u32 y)
{
    return buf[(u16)(aiContext->gridWidthTiles * y + x)];
}
