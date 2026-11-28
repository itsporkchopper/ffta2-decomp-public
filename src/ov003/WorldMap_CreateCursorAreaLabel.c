#include "types.h"

extern u8 *gWorldMap;
extern const s8 gWorldMapAreaPointIndices[];
extern s32 EventScript_GetWorldMapShipLineTravelMode(void);
extern s32 WorldMap_IsAreaEntryEnabled(s32 a);
extern void Text_InitMessageInput(u16 a, void *b);
extern u16 TextObject_CreateWithGlyphUpload(void *a);

#pragma opt_propagation off
void WorldMap_CreateCursorAreaLabel(void)
{
    u8 labelInput[0x160];
    u8 *worldMap;
    u8 *pointData;
    s32 areaId;
    s32 pointIndex;
    s32 pointByteOffset;
    u8 *pointBytes;
    s16 *areaPoint;
    if (*(s16 *)(gWorldMap + 0x837c) != -1) return;
    if (EventScript_GetWorldMapShipLineTravelMode() != 0) return;
    if (WorldMap_IsAreaEntryEnabled(*(s16 *)(gWorldMap + 0x100)) == 0) return;
    worldMap = gWorldMap;
    pointData = *(u8 **)(worldMap + 0xd8);
    areaId = *(s16 *)(worldMap + 0x100);
    pointIndex = gWorldMapAreaPointIndices[areaId];
    pointBytes = pointData + 8;
    pointByteOffset = pointIndex * 4;
    areaPoint = (s16 *)(pointBytes + pointIndex * 4);
    Text_InitMessageInput((s16)(areaId + 0xfa0), labelInput);
    *(s16 *)(labelInput + 0) = 0;
    *(s16 *)(labelInput + 2) = 0;
    *(s32 *)(labelInput + 0x154) = 1;
    *(u16 *)(gWorldMap + 0x837c) = TextObject_CreateWithGlyphUpload(labelInput);
    *(s32 *)(gWorldMap + 0x8380) = *(s16 *)(pointBytes + pointByteOffset);
    *(s32 *)(gWorldMap + 0x8384) = areaPoint[1];
}
