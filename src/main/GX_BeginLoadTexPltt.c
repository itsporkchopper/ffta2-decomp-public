#include "types.h"
typedef struct G { u32 f0; u32 f4; u32 f8; u32 fc; u32 f10; u32 f14; u32 f18; u32 f1c; } G;
extern G gGxTextureLoadState;
extern s32 GXi_DmaId;
extern u16 gGxTexturePaletteBankPageBases[];
extern s32 GX_ResetBankForTexPltt(void);
void GX_BeginLoadTexPltt(void)
{
    s32 v = GX_ResetBankForTexPltt();
    gGxTextureLoadState.fc = v;
    gGxTextureLoadState.f8 = gGxTexturePaletteBankPageBases[v >> 4] << 12;
}
