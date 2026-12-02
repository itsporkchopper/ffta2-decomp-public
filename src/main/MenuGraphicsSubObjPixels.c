#include "menu_graphics_unit_strip_storage.h"
#include "menu_graphics_shared_sub_resources.h"


extern u32 Heap_FreeById(s32 heapIndex, u32 *address);
extern u32 Heap_AllocById(s32, u32);
extern void DC_FlushRange(u32, u32);
extern void GXS_LoadOBJ(u32, u32, u32);

void MenuGraphics_UploadRetainedSubObjPixels(void)
{
    Heap_FreeById(10, &gMenuGraphicsSharedSubObjResource8LoadTail);
    gMenuGraphicsSharedSubObjResource5LoadPrefix.textureOffset = Heap_AllocById(10, gMenuGraphicsSharedSubObjResource5LoadPrefix.textureByteCount);
    DC_FlushRange((u32)gMenuGraphicsSharedSubObjResource5LoadPrefix.textureData, gMenuGraphicsSharedSubObjResource5LoadPrefix.textureByteCount);
    GXS_LoadOBJ((u32)gMenuGraphicsSharedSubObjResource5LoadPrefix.textureData, gMenuGraphicsSharedSubObjResource5LoadPrefix.textureOffset, gMenuGraphicsSharedSubObjResource5LoadPrefix.textureByteCount);
}

extern void Mem_FreeThunk(u32);

void MenuGraphics_UploadSubObjPixels(void)
{
    Heap_FreeById(10, &gMenuGraphicsSharedSubObjResource5LoadTail);
    gMenuGraphicsSharedSubObjResource8LoadPrefix.subObjResource8Load.textureOffset = Heap_AllocById(10, gMenuGraphicsSharedSubObjResource8LoadPrefix.subObjResource8Load.textureByteCount);
    DC_FlushRange((u32)gMenuGraphicsSharedSubObjResource8LoadPrefix.subObjResource8Load.textureData, gMenuGraphicsSharedSubObjResource8LoadPrefix.subObjResource8Load.textureByteCount);
    GXS_LoadOBJ((u32)gMenuGraphicsSharedSubObjResource8LoadPrefix.subObjResource8Load.textureData, gMenuGraphicsSharedSubObjResource8LoadPrefix.subObjResource8Load.textureOffset, gMenuGraphicsSharedSubObjResource8LoadPrefix.subObjResource8Load.textureByteCount);
    Mem_FreeThunk((u32)gMenuGraphicsSharedSubObjResource8LoadPrefix.subObjResource8Load.textureData);
    gMenuGraphicsSharedSubObjResource8LoadPrefix.subObjResource8Load.textureData = 0;
}

extern void MenuGraphics_ReleaseSprites(MenuGraphicsSpriteResource *, s32);

void MenuGraphics_ReallocateAndUploadSubObjPixels(void)
{
    if (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.presentationBytes.stripDisplayMode == 0) {
        MenuGraphics_ReleaseSprites(&gMenuGraphicsSharedSubObjResource8LoadPrefix.subObjResource8Load, 0);
    } else {
        Heap_FreeById(10, &gMenuGraphicsSharedSubObjResource8LoadTail);
    }
    gMenuGraphicsSharedSubObjResource5LoadPrefix.textureOffset = Heap_AllocById(10, gMenuGraphicsSharedSubObjResource5LoadPrefix.textureByteCount);
    DC_FlushRange((u32)gMenuGraphicsSharedSubObjResource5LoadPrefix.textureData, gMenuGraphicsSharedSubObjResource5LoadPrefix.textureByteCount);
    GXS_LoadOBJ((u32)gMenuGraphicsSharedSubObjResource5LoadPrefix.textureData, gMenuGraphicsSharedSubObjResource5LoadPrefix.textureOffset, gMenuGraphicsSharedSubObjResource5LoadPrefix.textureByteCount);
    if (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.presentationBytes.stripDisplayMode != 0) return;
    Mem_FreeThunk((u32)gMenuGraphicsSharedSubObjResource5LoadPrefix.textureData);
    gMenuGraphicsSharedSubObjResource5LoadPrefix.textureData = 0;
}
