#include "types.h"
extern void Heap_FreeById(s32, void *);
extern u32 Heap_AllocById(s32, u32);
extern void DC_FlushRange(u32, u32);
extern void GXS_LoadOBJ(u32, u32, u32);
extern char gMenuGraphicsSharedSubObjResource8LoadTail[];
extern struct { u32 pad[5]; u32 f14; u32 f18; u32 f1c; } gMenuGraphicsSharedSubObjResource5LoadPrefix;

void MenuGraphics_UploadRetainedSubObjPixels(void)
{
    Heap_FreeById(10, gMenuGraphicsSharedSubObjResource8LoadTail);
    gMenuGraphicsSharedSubObjResource5LoadPrefix.f1c = Heap_AllocById(10, gMenuGraphicsSharedSubObjResource5LoadPrefix.f14);
    DC_FlushRange(gMenuGraphicsSharedSubObjResource5LoadPrefix.f18, gMenuGraphicsSharedSubObjResource5LoadPrefix.f14);
    GXS_LoadOBJ(gMenuGraphicsSharedSubObjResource5LoadPrefix.f18, gMenuGraphicsSharedSubObjResource5LoadPrefix.f1c, gMenuGraphicsSharedSubObjResource5LoadPrefix.f14);
}
