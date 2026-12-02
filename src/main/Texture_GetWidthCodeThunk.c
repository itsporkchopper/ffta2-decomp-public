#include "types.h"

extern s32 Texture_GetWidthCode(s32 textureWidth);

s32 Texture_GetWidthCodeThunk(s32 textureWidth)
{
    return Texture_GetWidthCode(textureWidth);
}
