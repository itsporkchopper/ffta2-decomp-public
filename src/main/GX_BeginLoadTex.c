#include "types.h"
typedef struct G { u32 f0; u32 f4; u32 f8; u32 fc; u32 f10; u32 f14; u32 f18; u32 f1c; } G;
extern G gGxTextureLoadState;
typedef struct T { u16 v; u16 x; u16 y; } T;
extern const T gGxTextureFirstBankPageBaseView[];
extern const T gGxTextureSecondBankPageBaseView[];
extern const T gGxTextureFirstBlockPageCountView[];
extern u32 GX_ResetBankForTex(void);
void GX_BeginLoadTex(void)
{
    u32 i = GX_ResetBankForTex();
    gGxTextureLoadState.f14 = i;
    gGxTextureLoadState.f4 = gGxTextureFirstBankPageBaseView[i].v << 12;
    gGxTextureLoadState.f18 = gGxTextureSecondBankPageBaseView[i].v << 12;
    gGxTextureLoadState.f1c = gGxTextureFirstBlockPageCountView[i].v << 12;
}
