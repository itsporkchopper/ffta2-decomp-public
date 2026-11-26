#include "types.h"

typedef struct { u16 a, b, c; } R;
extern const u8 gUiInlineGraphicWidthTextureKeyStorage[];
extern const u8 gUiInlineGraphicRectIndices[];
extern s32 UiTexture_FindByName(const void *p);
extern R *UiTexture_GetRect(s32 a, s32 b);

u8 Text_GetInlineGraphicWidth(s32 i)
{
    R *r;
    s32 h = UiTexture_FindByName(gUiInlineGraphicWidthTextureKeyStorage);
    r = UiTexture_GetRect(h, gUiInlineGraphicRectIndices[i]);
    return r ? r->c : 0;
}
