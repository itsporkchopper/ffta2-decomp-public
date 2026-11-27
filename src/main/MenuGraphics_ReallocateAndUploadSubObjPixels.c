#include "types.h"
extern void MenuGraphics_ReleaseSprites(void *, s32);
extern void Heap_FreeById(s32, void *);
extern u32 Heap_AllocById(s32, u32);
extern void DC_FlushRange(u32, u32);
extern void GXS_LoadOBJ(u32, u32, u32);
extern void Mem_FreeThunk(u32);
extern char data_02130d78[];
extern char gMenuGraphicsSharedSubObjResource8LoadTail[];
extern struct { u8 pad[0x6d6]; u8 f6d6; } data_02130510;
extern struct { u32 pad[5]; u32 f14; u32 f18; u32 f1c; } data_02130da0;

void MenuGraphics_ReallocateAndUploadSubObjPixels(void)
{
    if (data_02130510.f6d6 == 0) {
        MenuGraphics_ReleaseSprites(data_02130d78, 0);
    } else {
        Heap_FreeById(10, gMenuGraphicsSharedSubObjResource8LoadTail);
    }
    data_02130da0.f1c = Heap_AllocById(10, data_02130da0.f14);
    DC_FlushRange(data_02130da0.f18, data_02130da0.f14);
    GXS_LoadOBJ(data_02130da0.f18, data_02130da0.f1c, data_02130da0.f14);
    if (data_02130510.f6d6 != 0) return;
    Mem_FreeThunk(data_02130da0.f18);
    data_02130da0.f18 = 0;
}
