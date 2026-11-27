#include "types.h"

extern struct { u8 f0, f1; u8 pad_a[2]; u16 h4; u8 pad_b[2]; u32 f8; u32 sharedGraphicsData; u32 f10; u32 f14; u32 f18; u32 f1c; u32 f20; u32 f24; u32 f28; u32 f2c; u32 f30; u32 f34; u32 f38; u8 pad_c[0x5a]; u16 h96; u8 pad_d[4]; u32 sharedGraphicsActive; } gItemInfoState;
extern struct { u8 pad[0x1c]; s32 characterOffset; u32 f20; } gItemInfoSharedCharacterLoad;
extern struct { u8 pad[0x18]; s32 paletteOffset; s32 heapId; } gItemInfoSharedObjPaletteLoad;
extern void MI_CpuFill8(void *destination, u32 fillByte, u32 byteCount);
extern void MenuGraphics_BeginResourceLoad(void *resource, s32 resourceIndex, s32 allocationCategory);

void ItemInfo_BeginSharedGraphicsLoad(void)
{
    if (gItemInfoState.sharedGraphicsData != 0) return;
    gItemInfoState.sharedGraphicsActive = 1;
    MI_CpuFill8(&gItemInfoSharedCharacterLoad, 0, 0x24);
    gItemInfoSharedCharacterLoad.characterOffset = -1;
    gItemInfoSharedCharacterLoad.f20 |= 2;
    MenuGraphics_BeginResourceLoad(&gItemInfoSharedCharacterLoad, 0x40, 0);
    MI_CpuFill8(&gItemInfoSharedObjPaletteLoad, 0, 0x24);
    gItemInfoSharedObjPaletteLoad.paletteOffset = -1;
    gItemInfoSharedObjPaletteLoad.heapId = 5;
    MenuGraphics_BeginResourceLoad(&gItemInfoSharedObjPaletteLoad, 0x2a, 2);
}
