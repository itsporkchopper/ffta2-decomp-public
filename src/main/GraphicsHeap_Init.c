#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#include "types.h"
typedef struct { u32 sizeBytes, b, c, d, e; } E;
typedef struct { u32 baseAddress, sizeBytes; u8 *c; } N;
typedef struct { u32 pad[2]; u32 startAddress, sizeBytes; } R;
typedef struct { u32 v[4]; } A;
extern E gHeaps[];
extern E gGraphicsHeapSizes[];
extern E gGraphicsHeapIds[];
extern E gSubBgCharacterHeaps[];
extern u8 gGraphicsSubBgBlankTileBuffer[];
extern u8 gHeapEntryPools[];
extern N *gGraphicsHeapRuntimeState[2];
extern const u32 gEventSceneAndUnitListSubBgCharacterHeapSizes[4];
extern const u32 gSubBgCharacterHeapSizesForModesFourThroughEightAndTen[4];
extern const u32 gTitleSubBgCharacterHeapSizes[4];
extern void GraphicsHeap_InitEntryPools(u32);
extern void MI_CpuFill8(void *, u32, u32);
extern void GraphicsHeap_ResetById(u32);
extern void *Mem_AllocHeap6(u32);
extern void TextureHeap_ResetDescriptor(void);
extern void PaletteHeap_ResetDescriptor(void);
extern R *Pool_AllocEntryThunk(void *, u32, u32);
extern void DList_Append(R *, void *);
extern void SubBgChar_ResetHeap(u32);
extern u32 SubBgChar_AllocBytes(u32, u32);
extern void SubBgChar_QueueTransfer(u32, void *, u32, u32, u32);

void GraphicsHeap_Init(u32 mode) {
    u32 i;
    R *freeRegion;
    GraphicsHeap_InitEntryPools(mode);
    MI_CpuFill8(gHeaps, 0, 0x12c);
    i = 0;
    goto c0;
b0:
    GraphicsHeap_ResetById(i);
    i++;
c0:
    if (i < 0xf) goto b0;
    switch (mode) {
    default:
        gHeaps[0].sizeBytes = 0x58000;
        gHeaps[0].b = 0x2000;
        gHeaps[1].sizeBytes = 0x40000;
        gHeaps[1].b = 0x14000;
        gHeaps[8].sizeBytes = 0x5a000;
        gHeaps[8].b = 0x6000;
        gHeaps[11].sizeBytes = 0x54000;
        gHeaps[11].b = 0x4000;
        gHeaps[2].sizeBytes = 0x2a000;
        gHeaps[2].b = 0x4000;
        break;
    case 2:
    case 3:
        gGraphicsHeapRuntimeState[0] = Mem_AllocHeap6(0x14);
        MI_CpuFill8(gGraphicsHeapRuntimeState[0], 0, 0x14);
        TextureHeap_ResetDescriptor();
        gGraphicsHeapRuntimeState[0]->baseAddress = 0x2e000;
        gGraphicsHeapRuntimeState[0]->sizeBytes = 0x12000;
        freeRegion = Pool_AllocEntryThunk(gHeapEntryPools, 6, 0x14);
        freeRegion->startAddress = gGraphicsHeapRuntimeState[0]->baseAddress;
        freeRegion->sizeBytes = gGraphicsHeapRuntimeState[0]->sizeBytes;
        DList_Append(freeRegion, (u8 *)gGraphicsHeapRuntimeState[0] + 8);
        gGraphicsHeapRuntimeState[1] = Mem_AllocHeap6(0x14);
        MI_CpuFill8(gGraphicsHeapRuntimeState[1], 0, 0x14);
        PaletteHeap_ResetDescriptor();
        gGraphicsHeapRuntimeState[1]->baseAddress = 0;
        gGraphicsHeapRuntimeState[1]->sizeBytes = 0x800;
        freeRegion = Pool_AllocEntryThunk(gHeapEntryPools, 6, 0x14);
        freeRegion->startAddress = gGraphicsHeapRuntimeState[1]->baseAddress;
        freeRegion->sizeBytes = gGraphicsHeapRuntimeState[1]->sizeBytes;
        DList_Append(freeRegion, (u8 *)gGraphicsHeapRuntimeState[1] + 8);
        {
            A baseOffsets = {0, 0, 0, 0};
            A heapSizes;
            heapSizes = *(const A *)gEventSceneAndUnitListSubBgCharacterHeapSizes;
            i = 0;
            goto c1;
b1:
            MI_CpuFill8(&gSubBgCharacterHeaps[i], 0, 0x14);
            SubBgChar_ResetHeap(i);
            gSubBgCharacterHeaps[i].sizeBytes = baseOffsets.v[i];
            ((E *)&gSubBgCharacterHeaps[0].b)[i].sizeBytes = heapSizes.v[i];
            freeRegion = Pool_AllocEntryThunk(gHeapEntryPools, 3, 0x14);
            freeRegion->startAddress = gSubBgCharacterHeaps[i].sizeBytes;
            freeRegion->sizeBytes = ((E *)&gSubBgCharacterHeaps[0].b)[i].sizeBytes;
            DList_Append(freeRegion, &gSubBgCharacterHeaps[i].c);
            if (i != 0) {
                u32 blankTileOffset = SubBgChar_AllocBytes(i, 0x20);
                MI_CpuFill8(gGraphicsSubBgBlankTileBuffer, 0, 0x20);
                SubBgChar_QueueTransfer(i, gGraphicsSubBgBlankTileBuffer, blankTileOffset, 0x20, 0);
            }
            i++;
c1:
            if (i < 4) goto b1;
        }
        gHeaps[0].sizeBytes = 0x58000;
        gHeaps[0].b = 0x2000;
        gHeaps[1].sizeBytes = 0x40000;
        gHeaps[1].b = 0x14000;
        gHeaps[8].sizeBytes = 0x5a000;
        gHeaps[8].b = 0x6000;
        gHeaps[11].sizeBytes = 0x54000;
        gHeaps[11].b = 0x4000;
        gHeaps[2].sizeBytes = 0x2a000;
        gHeaps[2].b = 0x4000;
        break;
    case 4: case 5: case 6: case 7: case 8: case 10:
        gHeaps[13].sizeBytes = 0;
        gHeaps[13].b = 0x2c000;
        gHeaps[14].sizeBytes = 0x2e00;
        gHeaps[14].b = 0x1200;
        i = 13;
        goto c2;
b2:
        if (i < 8) {
            freeRegion = Pool_AllocEntryThunk(gHeapEntryPools, 4, 0x14);
        } else if (i < 13) {
            freeRegion = Pool_AllocEntryThunk(gHeapEntryPools, 3, 0x14);
        } else {
            freeRegion = Pool_AllocEntryThunk(gHeapEntryPools, 6, 0x14);
        }
        freeRegion->startAddress = gHeaps[i].sizeBytes;
        freeRegion->sizeBytes = gGraphicsHeapSizes[i].sizeBytes;
        DList_Append(freeRegion, &gHeaps[i].c);
        gGraphicsHeapIds[i].sizeBytes = i;
        i++;
c2:
        if (i <= 14) goto b2;
        {
            A baseOffsets = {0, 0, 0, 0};
            A heapSizes;
            heapSizes = *(const A *)gSubBgCharacterHeapSizesForModesFourThroughEightAndTen;
            i = 0;
            goto c3;
b3:
            MI_CpuFill8(&gSubBgCharacterHeaps[i], 0, 0x14);
            SubBgChar_ResetHeap(i);
            gSubBgCharacterHeaps[i].sizeBytes = baseOffsets.v[i];
            ((E *)&gSubBgCharacterHeaps[0].b)[i].sizeBytes = heapSizes.v[i];
            freeRegion = Pool_AllocEntryThunk(gHeapEntryPools, 3, 0x14);
            freeRegion->startAddress = gSubBgCharacterHeaps[i].sizeBytes;
            freeRegion->sizeBytes = ((E *)&gSubBgCharacterHeaps[0].b)[i].sizeBytes;
            DList_Append(freeRegion, &gSubBgCharacterHeaps[i].c);
            if (i != 0) {
                u32 blankTileOffset = SubBgChar_AllocBytes(i, 0x20);
                MI_CpuFill8(gGraphicsSubBgBlankTileBuffer, 0, 0x20);
                SubBgChar_QueueTransfer(i, gGraphicsSubBgBlankTileBuffer, blankTileOffset, 0x20, 0);
            }
            i++;
c3:
            if (i < 4) goto b3;
        }
        gHeaps[0].sizeBytes = 0x58000;
        gHeaps[0].b = 0x2000;
        gHeaps[1].sizeBytes = 0x2c000;
        gHeaps[1].b = 0x2e000;
        gHeaps[8].sizeBytes = 0x5a000;
        gHeaps[8].b = 0x6000;
        gHeaps[11].sizeBytes = 0;
        gHeaps[11].b = 0;
        gHeaps[2].sizeBytes = 0;
        gHeaps[2].b = 0;
        break;
    case 9:
        {
            A baseOffsets = {0, 0, 0, 0};
            A heapSizes;
            heapSizes = *(const A *)gTitleSubBgCharacterHeapSizes;
            i = 0;
            goto c4;
b4:
            MI_CpuFill8(&gSubBgCharacterHeaps[i], 0, 0x14);
            SubBgChar_ResetHeap(i);
            gSubBgCharacterHeaps[i].sizeBytes = baseOffsets.v[i];
            ((E *)&gSubBgCharacterHeaps[0].b)[i].sizeBytes = heapSizes.v[i];
            freeRegion = Pool_AllocEntryThunk(gHeapEntryPools, 3, 0x14);
            freeRegion->startAddress = gSubBgCharacterHeaps[i].sizeBytes;
            freeRegion->sizeBytes = ((E *)&gSubBgCharacterHeaps[0].b)[i].sizeBytes;
            DList_Append(freeRegion, &gSubBgCharacterHeaps[i].c);
            i++;
c4:
            if (i < 4) goto b4;
        }
        gHeaps[0].sizeBytes = 0x40000;
        gHeaps[0].b = 0x20000;
        gHeaps[1].sizeBytes = 0;
        gHeaps[1].b = 0;
        gHeaps[8].sizeBytes = 0x10000;
        gHeaps[8].b = 0x30000;
        gHeaps[11].sizeBytes = 0;
        gHeaps[11].b = 0;
        gHeaps[2].sizeBytes = 0;
        gHeaps[2].b = 0;
        break;
    }
    gHeaps[3].sizeBytes = 0xc00;
    gHeaps[3].b = 0xc00;
    gHeaps[9].sizeBytes = 0x1800;
    gHeaps[9].b = 0x1600;
    gHeaps[4].sizeBytes = 0;
    gHeaps[4].b = 0x4000;
    gHeaps[5].sizeBytes = 0;
    gHeaps[5].b = 0x200;
    gHeaps[6].sizeBytes = 0;
    gHeaps[6].b = 0x4000;
    gHeaps[7].sizeBytes = 0x4000;
    gHeaps[7].b = 0x200;
    gHeaps[10].sizeBytes = 0;
    gHeaps[10].b = 0x4000;
    gHeaps[12].sizeBytes = 0x3e00;
    gHeaps[12].b = 0x200;
    i = 0;
    goto c5;
b5:
    if (i < 8) {
            freeRegion = Pool_AllocEntryThunk(gHeapEntryPools, 4, 0x14);
        } else if (i < 13) {
            freeRegion = Pool_AllocEntryThunk(gHeapEntryPools, 3, 0x14);
        } else {
            freeRegion = Pool_AllocEntryThunk(gHeapEntryPools, 6, 0x14);
        }
    freeRegion->startAddress = gHeaps[i].sizeBytes;
    freeRegion->sizeBytes = gGraphicsHeapSizes[i].sizeBytes;
    DList_Append(freeRegion, &gHeaps[i].c);
    gGraphicsHeapIds[i].sizeBytes = i;
    i++;
c5:
    if (i < 0xd) goto b5;
}

const u32 gEventSceneAndUnitListSubBgCharacterHeapSizes[4] = { 32768, 32768, 32768, 16384 };
const u32 gSubBgCharacterHeapSizesForModesFourThroughEightAndTen[4] = { 32768, 32768, 32768, 16384 };
const u32 gTitleSubBgCharacterHeapSizes[4] = { 32768, 32768, 32768, 16384 };
