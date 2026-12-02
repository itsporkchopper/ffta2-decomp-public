#include "types.h"
#include "sprite_instance.h"
extern u32 Map_GetMaskedTileFlags(u32 tileX, u32 tileY);
s32 UnitActor_UpdateInstanceTileVertexColorMode(SpriteInstance *instance)
{
    u32 tileFlags = Map_GetMaskedTileFlags((u8)(instance->worldX / 32), (u8)(instance->worldZ / 32));
    if (tileFlags & 0x2000) instance->flags |= SPRITE_INSTANCE_FLAG_TILE_VERTEX_COLOR; else instance->flags &= ~SPRITE_INSTANCE_FLAG_TILE_VERTEX_COLOR;
    return 0;
}
