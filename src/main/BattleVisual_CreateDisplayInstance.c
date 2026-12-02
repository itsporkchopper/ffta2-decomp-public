#include "types.h"
typedef struct { u32 f0, f4; u32 p8; u32 displayKind; struct { u32 f0, f4; } *displayInstance; u32 animationTimeBits, animationEndTimeBits; float animationTimeStep; u8 p20[6]; u16 f26; u8 p28[4]; s32 paletteBufferAddress; } BattleDisplayInstanceSlotPrefixView;
extern BattleDisplayInstanceSlotPrefixView *BattleVisual_FindUnusedDisplayInstanceSlot(void *);
extern s32 Graphics_CalculateDisplayPaletteBufferSize(u32, u32);
extern s32 Heap_AllocById(s32, s32);
extern u32 Graphics_CalculateDisplayInstanceStorageSize(u32, u32);
extern void *Mem_AllocHeap5Tail(s32 size);
extern void MI_CpuFill8(void *, u32, u32);
extern void Graphics_BuildDisplayInstanceNodes(void *, s32);
extern void BattleVisual_PrependActiveDisplay(void *, BattleDisplayInstanceSlotPrefixView *);
BattleDisplayInstanceSlotPrefixView *BattleVisual_CreateDisplayInstance(u8 *displayContext, u32 displayKind, u32 u, u32 animationResourceIndex, u32 displayResourceIndex)
{
    BattleDisplayInstanceSlotPrefixView *displaySlot;
    u32 animationResourceAddress, displayResourceAddress;
    s32 paletteBufferAddress;
    u32 instanceStorageByteCount;
    displaySlot = BattleVisual_FindUnusedDisplayInstanceSlot(displayContext);
    if (displaySlot == 0) return 0;
    displaySlot->f0 = 0;
    displaySlot->f4 = 0;
    displaySlot->displayKind = displayKind;
    displaySlot->f26 = 0;
    animationResourceAddress = *(u32 *)(displayContext + 0x6bc + animationResourceIndex * 4);
    displayResourceAddress = *(u32 *)(displayContext + 0x6bc + displayResourceIndex * 4);
    paletteBufferAddress = Graphics_CalculateDisplayPaletteBufferSize(animationResourceAddress, displayResourceAddress);
    if (paletteBufferAddress == 0) paletteBufferAddress = -1; else paletteBufferAddress = Heap_AllocById(9, paletteBufferAddress);
    displaySlot->paletteBufferAddress = paletteBufferAddress;
    displaySlot->animationEndTimeBits = *(u32 *)(animationResourceAddress + 4);
    displaySlot->animationTimeBits = 0;
    displaySlot->animationTimeStep = 0.016666668f;
    instanceStorageByteCount = Graphics_CalculateDisplayInstanceStorageSize(animationResourceAddress, displayResourceAddress);
    displaySlot->displayInstance = Mem_AllocHeap5Tail(instanceStorageByteCount);
    MI_CpuFill8(displaySlot->displayInstance, 0, instanceStorageByteCount);
    displaySlot->displayInstance->f4 = animationResourceAddress;
    displaySlot->displayInstance->f0 = displayResourceAddress;
    Graphics_BuildDisplayInstanceNodes(displaySlot->displayInstance, displaySlot->paletteBufferAddress);
    BattleVisual_PrependActiveDisplay(displayContext, displaySlot);
    return displaySlot;
}
