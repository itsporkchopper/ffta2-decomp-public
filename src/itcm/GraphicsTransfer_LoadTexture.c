#include "types.h"

extern void GX_BeginLoadTex(void);
extern void GX_LoadTex(s32, s32, s32);
extern void GX_EndLoadTex(void);

void GraphicsTransfer_LoadTexture(s32 source, s32 offset, s32 byteCount) {
    GX_BeginLoadTex();
    GX_LoadTex(source, offset, byteCount);
    GX_EndLoadTex();
}
