#include "types.h"

extern const u8 gTextInlineGraphicsLoadTextureName[];
extern s32 data_021299c4[];
extern s32 data_021299bc[];
extern s32 data_021299b4[];
extern s32 data_021299ac[];
extern struct { u32 pad; u8 b; } data_02129998;
extern void UiTexture_GetOrLoad(s32 a, const void *b, s32 c, s32 d);

void Text_InitializeInlineGraphicsState(void)
{
    s32 i;
    UiTexture_GetOrLoad(0, gTextInlineGraphicsLoadTextureName, 2, 0);
    i = 0;
    goto cond;
body:
        data_021299c4[i] = -1;
        data_021299bc[i] = -1;
        data_021299b4[i] = 0;
        data_021299ac[i] = 0;
    i++;
cond:
    if (i < 2) goto body;
    data_02129998.b = 0;
}
