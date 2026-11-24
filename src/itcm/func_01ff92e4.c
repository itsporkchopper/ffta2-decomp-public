#include "types.h"

extern void GX_BeginLoadTex(void);
extern void GX_LoadTex(s32, s32, s32);
extern void GX_EndLoadTex(void);

void func_01ff92e4(s32 a, s32 b, s32 c) {
    GX_BeginLoadTex();
    GX_LoadTex(a, b, c);
    GX_EndLoadTex();
}
