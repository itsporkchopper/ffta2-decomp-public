#include "world_map_state.h"

extern WorldMapState *gWorldMap;
extern const s8 gWorldMapAreaPointIndices[];
extern s32 EventScript_GetWorldMapShipLineTravelMode(void);
extern s32 WorldMap_IsAreaEntryEnabled(s32 n);
extern void Text_InitMessageInput(u16 messageId, void *input);
extern u16 TextObject_CreateWithGlyphUpload(void *textParameters);

#pragma opt_propagation off
void WorldMap_CreateCursorAreaLabel(void)
{
    u8 labelInput[0x160];
    WorldMapState *worldMap;
    u8 *pointData;
    s32 areaId;
    s32 pointIndex;
    s32 pointByteOffset;
    u8 *pointBytes;
    s16 *areaPoint;
    if (gWorldMap->areaLabelTextObjectId != -1) return;
    if (EventScript_GetWorldMapShipLineTravelMode() != 0) return;
    if (WorldMap_IsAreaEntryEnabled(gWorldMap->cursorAreaId) == 0) return;
    worldMap = gWorldMap;
    pointData = worldMap->worldPointData;
    areaId = worldMap->cursorAreaId;
    pointIndex = gWorldMapAreaPointIndices[areaId];
    pointBytes = pointData + 8;
    pointByteOffset = pointIndex * 4;
    areaPoint = (s16 *)(pointBytes + pointIndex * 4);
    Text_InitMessageInput((s16)(areaId + 0xfa0), labelInput);
    *(s16 *)(labelInput + 0) = 0;
    *(s16 *)(labelInput + 2) = 0;
    *(s32 *)(labelInput + 0x154) = 1;
    gWorldMap->areaLabelTextObjectId = TextObject_CreateWithGlyphUpload(labelInput);
    gWorldMap->areaLabelX = *(s16 *)(pointBytes + pointByteOffset);
    gWorldMap->areaLabelY = areaPoint[1];
}
