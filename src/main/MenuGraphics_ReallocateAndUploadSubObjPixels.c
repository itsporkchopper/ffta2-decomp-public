#include "types.h"
extern void MenuGraphics_ReleaseSprites(void *, s32);
extern void Heap_FreeById(s32, void *);
extern u32 Heap_AllocById(s32, u32);
extern void DC_FlushRange(u32, u32);
extern void GXS_LoadOBJ(u32, u32, u32);
extern void Mem_FreeThunk(u32);
extern char gMenuGraphicsSharedSubObjResource8LoadPrefix[];
extern char gMenuGraphicsSharedSubObjResource8LoadTail[];
extern struct { u8 pad[0x6d6]; u8 f6d6; } gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix;
extern struct { u32 pad[5]; u32 f14; u32 f18; u32 f1c; } gMenuGraphicsSharedSubObjResource5LoadPrefix;

void MenuGraphics_ReallocateAndUploadSubObjPixels(void)
{
    if (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.f6d6 == 0) {
        MenuGraphics_ReleaseSprites(gMenuGraphicsSharedSubObjResource8LoadPrefix, 0);
    } else {
        Heap_FreeById(10, gMenuGraphicsSharedSubObjResource8LoadTail);
    }
    gMenuGraphicsSharedSubObjResource5LoadPrefix.f1c = Heap_AllocById(10, gMenuGraphicsSharedSubObjResource5LoadPrefix.f14);
    DC_FlushRange(gMenuGraphicsSharedSubObjResource5LoadPrefix.f18, gMenuGraphicsSharedSubObjResource5LoadPrefix.f14);
    GXS_LoadOBJ(gMenuGraphicsSharedSubObjResource5LoadPrefix.f18, gMenuGraphicsSharedSubObjResource5LoadPrefix.f1c, gMenuGraphicsSharedSubObjResource5LoadPrefix.f14);
    if (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.f6d6 != 0) return;
    Mem_FreeThunk(gMenuGraphicsSharedSubObjResource5LoadPrefix.f18);
    gMenuGraphicsSharedSubObjResource5LoadPrefix.f18 = 0;
}
