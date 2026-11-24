#include "types.h"
extern void func_020a18a4(s32, void *);
extern u32 func_020a1768(s32, u32);
extern void DC_FlushRange(u32, u32);
extern void GXS_LoadOBJ(u32, u32, u32);
extern char data_02130d94[];
extern struct { u32 pad[5]; u32 f14; u32 f18; u32 f1c; } data_02130da0;

void func_020aa0cc(void)
{
    func_020a18a4(10, data_02130d94);
    data_02130da0.f1c = func_020a1768(10, data_02130da0.f14);
    DC_FlushRange(data_02130da0.f18, data_02130da0.f14);
    GXS_LoadOBJ(data_02130da0.f18, data_02130da0.f1c, data_02130da0.f14);
}
