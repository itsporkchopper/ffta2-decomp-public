#include "types.h"
u8 *Battle_GetAiTargetTileIndexList(u8 *o)
{
    return o + 0x80 + *(s32 *)(o + 0x74) * 0x802;
}
