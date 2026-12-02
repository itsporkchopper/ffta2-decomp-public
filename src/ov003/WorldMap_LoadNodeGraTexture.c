#include "world_map_state.h"
#pragma opt_strength_reduction off

typedef struct Self {
    void *pad[3];
    void (*wait)(s32);
} Self;
typedef struct Ent {
    u8 pad0[4]; s8 b4; u8 pad5[3];
    s32 paletteOffset;
    u8 padc[4];
    s8 data[0x800];
} Ent;
typedef struct Hd {
    u16 h0, h2, rowCount;
    u8 b6, b7;
} Hd;

extern WorldMapState *gWorldMap;
extern u8 gWorldMapNodeGraTextureKey[];
extern void MI_CpuFill8(void *, u32, u32);
extern void *UiTexture_CreateFromPixelBuffer(void *, void *, void *, s32);
extern u32 UiTexture_AddPaletteFromMemory(void *, void *, s32);
extern s32 UiResource_AreLoadsComplete(void);
extern void UiTexture_QueuePixelUpload(void *, void *);
extern void UiTexture_QueuePaletteSlotUpload(void *, void *, s32, u32);
extern s32 UiTexture_PollTransfers(void *, s32);

void WorldMap_LoadNodeGraTexture(s32 nodeGraRecordIndex, Self *self)
{
    Hd textureHeader;
    WorldMapState *worldMap;
    Ent *nodeGraRecord;
    s32 paletteOffset;
    s32 j, i, k;
    s32 one;
    void *texture;
    u32 paletteSlot;
    s8 *recordData;

    worldMap = gWorldMap;
    nodeGraRecord = (Ent *)(worldMap->nodeGraRecords + nodeGraRecordIndex * 0x810);
    textureHeader.h0 = 0;
    textureHeader.h2 = 0x20;
    textureHeader.rowCount = 0x30;
    textureHeader.b6 = nodeGraRecord->b4;
    recordData = nodeGraRecord->data;
    textureHeader.b7 = 1;
    paletteOffset = nodeGraRecord->paletteOffset;
    MI_CpuFill8(worldMap->nodeGraPixelBuffer, 0, 0x600);
    i = 0;
    goto c1;
b1:
    j = 0;
    goto c2;
b2:
    k = j + i * 0x20;
    gWorldMap->nodeGraPixelBuffer[k] = recordData[k];
    j++;
c2:
    if (j < 0x20) goto b2;
    i++;
c1:
    if (i < textureHeader.rowCount) goto b1;
    if (gWorldMap->nodeGraTexture == 0) {
        texture = UiTexture_CreateFromPixelBuffer(&textureHeader, gWorldMap->nodeGraPixelBuffer, gWorldMapNodeGraTextureKey, 3);
        paletteSlot = UiTexture_AddPaletteFromMemory(texture, recordData + paletteOffset, 0x200) & 0xff;
        one = 1;
        for (;;) {
            if (UiResource_AreLoadsComplete() != 0) break;
            self->wait(one);
        }
        gWorldMap->nodeGraTexture = texture;
        gWorldMap->nodeGraPaletteSlot = paletteSlot;
        return;
    }
    UiTexture_QueuePixelUpload(gWorldMap->nodeGraTexture, gWorldMap->nodeGraPixelBuffer);
    UiTexture_QueuePaletteSlotUpload(gWorldMap->nodeGraTexture, recordData + paletteOffset, 0x200, gWorldMap->nodeGraPaletteSlot);
    one = 1;
    j = 0;
    for (;;) {
        if (UiTexture_PollTransfers(gWorldMap->nodeGraTexture, j) != 0) break;
        self->wait(one);
    }
}
