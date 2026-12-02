#include "battle_action.h"

void Array_WriteSignedByteGridCell(UnitAiRuntime *aiContext, s8 *buf, u32 x, u32 y, s8 value, u32 add)
{
    if (add) {
        u16 i = aiContext->gridWidthTiles * y + x;
        buf[i] += value;
    } else {
        buf[(u16)(aiContext->gridWidthTiles * y + x)] = value;
    }
}
