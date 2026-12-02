#include "types.h"
typedef struct { s32 a; s32 b; } E;
typedef struct { u8 pad[7]; u8 rectCount; E *rects; } UiTextureRectListView;
E *UiTexture_GetRect(UiTextureRectListView *texture, s32 rectIndex) {
    s32 clampedIndex;
    if (texture == 0) {
        return 0;
    }
    if (rectIndex < 0) {
        clampedIndex = 0;
    } else {
        clampedIndex = texture->rectCount - 1;
        if (rectIndex <= clampedIndex) {
            clampedIndex = rectIndex;
        }
    }
    return texture->rects + clampedIndex;
}
