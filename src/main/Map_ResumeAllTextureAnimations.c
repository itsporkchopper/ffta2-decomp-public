#include "map_texture_animation.h"
typedef struct { u8 p0[8]; u8 animationCount; } TextureAnimationSectionPrefixView;
typedef struct { u8 p0[0xc]; u32 : 4; s32 textureAnimationUpdatesEnabled : 1; u8 p1[0xf0 - 0x10]; u8 p2[0x10]; TextureAnimationSectionPrefixView *textureAnimationSection; u8 p3[8]; MapTextureAnimation *textureAnimationStates; } MapControlTextureAnimationPrefixView;
extern MapControlTextureAnimationPrefixView *gMapControl;
extern s32 Map_IsLoaded();
void Map_ResumeAllTextureAnimations(void)
{
    u8 i;
    if (Map_IsLoaded() == 0) return;
    if (gMapControl->textureAnimationUpdatesEnabled == 0 || gMapControl->textureAnimationSection == 0) return;
    i = 0;
    goto cond;
body:
    Map_ResumeTextureAnimation(gMapControl->textureAnimationStates[i].definition->id);
    i = i + 1;
cond:
    if (i < gMapControl->textureAnimationSection->animationCount) goto body;
}
