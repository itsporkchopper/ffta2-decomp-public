#include "types.h"

extern s32 Texture_GetHeightCode(s32 height);

s32 Texture_GetHeightCodeThunk(s32 height)
{
    return Texture_GetHeightCode(height);
}
