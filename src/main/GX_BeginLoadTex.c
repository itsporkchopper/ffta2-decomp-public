#include "types.h"
typedef struct G { u32 f0; u32 f4; u32 f8; u32 fc; u32 f10; u32 f14; u32 f18; u32 f1c; } G;
extern G gGxTextureLoadState;
typedef struct T { u16 v; u16 x; u16 y; } T;
extern const T data_02118888[];
extern const T data_0211888a[];
extern const T data_0211888c[];
extern u32 GX_ResetBankForTex(void);
void GX_BeginLoadTex(void)
{
    u32 i = GX_ResetBankForTex();
    gGxTextureLoadState.f14 = i;
    gGxTextureLoadState.f4 = data_02118888[i].v << 12;
    gGxTextureLoadState.f18 = data_0211888a[i].v << 12;
    gGxTextureLoadState.f1c = data_0211888c[i].v << 12;
}
