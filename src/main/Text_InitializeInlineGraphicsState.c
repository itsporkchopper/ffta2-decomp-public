#include "types.h"

extern const u8 gTextInlineGraphicsLoadTextureName[];
extern s32 gTextInlineItemIconTextureOffsetStorage[];
extern s32 gTextInlineItemIconPaletteOffsets[];
extern s32 gTextInlineItemIconTextureBuffers[];
extern s32 gTextInlineItemIconPaletteBuffers[];
extern struct { u32 pad; u8 b; } gTextInlineGraphicsAndWindowResumeStorage;
extern void UiTexture_GetOrLoad(s32 a, const void *b, s32 c, s32 d);

void Text_InitializeInlineGraphicsState(void)
{
    s32 i;
    UiTexture_GetOrLoad(0, gTextInlineGraphicsLoadTextureName, 2, 0);
    i = 0;
    goto cond;
body:
        gTextInlineItemIconTextureOffsetStorage[i] = -1;
        gTextInlineItemIconPaletteOffsets[i] = -1;
        gTextInlineItemIconTextureBuffers[i] = 0;
        gTextInlineItemIconPaletteBuffers[i] = 0;
    i++;
cond:
    if (i < 2) goto body;
    gTextInlineGraphicsAndWindowResumeStorage.b = 0;
}
