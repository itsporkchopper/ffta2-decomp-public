#include "types.h"
extern void Heap_FreeById(s32, void *);
extern u32 Heap_AllocById(s32, u32);
extern void DC_FlushRange(u32, u32);
extern void GXS_LoadOBJ(u32, u32, u32);
extern void Mem_FreeThunk(u32);
extern char gMenuGraphicsSharedSubObjResource5LoadTail[];
extern struct { u32 pad[5]; u32 f14; u32 f18; u32 f1c; } data_02130d78;

void MenuGraphics_UploadSubObjPixels(void)
{
    Heap_FreeById(10, gMenuGraphicsSharedSubObjResource5LoadTail);
    data_02130d78.f1c = Heap_AllocById(10, data_02130d78.f14);
    DC_FlushRange(data_02130d78.f18, data_02130d78.f14);
    GXS_LoadOBJ(data_02130d78.f18, data_02130d78.f1c, data_02130d78.f14);
    Mem_FreeThunk(data_02130d78.f18);
    data_02130d78.f18 = 0;
}
