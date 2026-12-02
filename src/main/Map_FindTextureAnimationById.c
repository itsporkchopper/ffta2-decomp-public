#include "map_texture_animation.h"
typedef struct { u8 pad0[8]; u8 animationCount; } TextureAnimationSectionPrefixView;
typedef struct {
    u8 pad[0xc];
    s32 pad2 : 4;
    s32 textureAnimationUpdatesEnabled : 1;
    s32 rest : 27;
    u8 pad3[0xf0];
    TextureAnimationSectionPrefixView *textureAnimationSection;
    u8 pad4[8];
    MapTextureAnimation *textureAnimationStates;
} MapControlTextureAnimationPrefixView;
extern MapControlTextureAnimationPrefixView *gMapControl;
extern s32 Map_IsLoaded(u32);
MapTextureAnimation *Map_FindTextureAnimationById(u32 animationId)
{
    MapControlTextureAnimationPrefixView *mapControl;
    u8 i;
    TextureAnimationSectionPrefixView *animationSection;
    MapTextureAnimation *animationState;
    if (Map_IsLoaded(animationId) == 0) return 0;
    mapControl = gMapControl;
    if (mapControl->textureAnimationUpdatesEnabled == 0) return 0;
    animationSection = mapControl->textureAnimationSection;
    if (animationSection == 0) return 0;
    i = 0;
    goto cond;
body:
    animationState = mapControl->textureAnimationStates + i;
    if (animationState->definition->id == animationId) return animationState;
    i++;
cond:
    if (i < ((volatile TextureAnimationSectionPrefixView *)mapControl->textureAnimationSection)->animationCount) goto body;
    return 0;
}
