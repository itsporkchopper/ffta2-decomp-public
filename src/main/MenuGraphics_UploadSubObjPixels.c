#include "types.h"
extern void Heap_FreeById(s32, void *);
extern u32 Heap_AllocById(s32, u32);
extern void DC_FlushRange(u32, u32);
extern void GXS_LoadOBJ(u32, u32, u32);
extern void Mem_FreeThunk(u32);
extern char gMenuGraphicsSharedSubObjResource5LoadTail[];
extern struct { u32 pad[5]; u32 f14; u32 f18; u32 f1c; } gMenuGraphicsSharedSubObjResource8LoadPrefix;

void MenuGraphics_UploadSubObjPixels(void)
{
    Heap_FreeById(10, gMenuGraphicsSharedSubObjResource5LoadTail);
    gMenuGraphicsSharedSubObjResource8LoadPrefix.f1c = Heap_AllocById(10, gMenuGraphicsSharedSubObjResource8LoadPrefix.f14);
    DC_FlushRange(gMenuGraphicsSharedSubObjResource8LoadPrefix.f18, gMenuGraphicsSharedSubObjResource8LoadPrefix.f14);
    GXS_LoadOBJ(gMenuGraphicsSharedSubObjResource8LoadPrefix.f18, gMenuGraphicsSharedSubObjResource8LoadPrefix.f1c, gMenuGraphicsSharedSubObjResource8LoadPrefix.f14);
    Mem_FreeThunk(gMenuGraphicsSharedSubObjResource8LoadPrefix.f18);
    gMenuGraphicsSharedSubObjResource8LoadPrefix.f18 = 0;
}
