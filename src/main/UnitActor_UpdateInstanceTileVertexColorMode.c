#include "types.h"
extern u32 Map_GetMaskedTileFlags(u32 x, u32 y);
typedef struct { u8 p[0x10]; u32 instanceFlags; s16 worldX; s16 f16; s16 worldZ; } InstanceTileColorAccess;
s32 UnitActor_UpdateInstanceTileVertexColorMode(InstanceTileColorAccess *instance)
{
    u32 tileFlags = Map_GetMaskedTileFlags((u8)(instance->worldX / 32), (u8)(instance->worldZ / 32));
    if (tileFlags & 0x2000) instance->instanceFlags |= 0x2000000; else instance->instanceFlags &= ~0x2000000;
    return 0;
}
