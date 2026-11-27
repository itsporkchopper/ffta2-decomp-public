#include "types.h"

typedef struct WorldMapMiniTilemapResourceView {
    u8 pad0[0x14];
    s32 tilemapByteCount;
    u16 *tilemapData;
    u8 pad1c[0x28 - 0x1c];
} WorldMapMiniTilemapResourceView;

typedef struct WorldMapMiniDetailStateView {
    u8 pad0[0x100];
    s32 areaGroupIndex;
    u8 pad104[0x490 - 0x104];
    WorldMapMiniTilemapResourceView tilemapResources[3];
    u8 pad508[0x57c - 0x508];
    u32 detailTextIds[16];
    s32 detailTextCount;
    u8 characterBackupStorage[0x5cc - 0x5c0];
    s8 f5cc[8];
} WorldMapMiniDetailStateView;

typedef struct WorldMapMiniWorldStateView {
    u8 pad0[0x9c];
    u8 b0 : 1;
} WorldMapMiniWorldStateView;

extern WorldMapMiniDetailStateView *gWorldMapMiniRuntimeState;
extern u8 *Auction_GetSavedState(void);
extern s32 SaveData_GetByteVariable(s32);
extern s32 Auction_TestMappedAssignmentGroupFlag(s32);
extern void WorldMapMini_DisableSpriteEntriesByKey(s32);
extern void WorldMapMini_DestroyDetailTextObjects(void);
extern void WorldMapMini_BuildDetailValueSprites(void);
extern u8 *Auction_GetGroupRecord(s32);
extern void WorldMapMini_WriteTwoDigitTiles(u16 *tilemap, s32 tileX, s32 tileY, s32 value);
extern s32 Auction_GetAssignmentGroupFlagMaskOne(s32);
extern u32 WorldMapMini_CreateTileText(u32 messageId, s32 tileX, s32 tileY);
extern void WorldMapMini_CopyDetailRowTemplateTiles(u16 *tilemap, s32 detailRowIndex);
extern void WorldMapMini_FillDetailRowFromTemplateCell(u16 *tilemap, s32 detailRowIndex);
extern void WorldMapMini_UpdateDetailRowPalettes(void);
extern s32 Auction_GetAssignedBidder(s32);
extern void WorldMapMini_Write2x3TilePattern(u16 *tilemap, s32 tileX, s32 tileY, s32 patternKind);
extern void WorldMapMini_Write2x2TilePattern(u16 *tilemap, s32 tileX, s32 tileY, s32 patternIndex, u32 paletteBank);
extern u32 WorldMapMini_CreateTileTextWithCenterFlag(u32 messageId, s32 tileX, s32 tileY, u32 centerFlag);
extern void MenuGraphics_QueueSubBgTilemap(WorldMapMiniTilemapResourceView *, s32);
extern void MenuGraphics_QueueSubBgTilemapUpdate(WorldMapMiniTilemapResourceView *, s32);

#pragma opt_strength_reduction off
#pragma opt_common_subs off
#pragma opt_lifetimes off
void WorldMapMini_RebuildDetailContent(s32 detailViewMode)
{
    s32 id;
    s32 v;
    s32 assignmentGroupFlagMaskOne;
    u16 *detailTilemap;
    u8 *worldData;
    s32 i;
    s32 rowTileOffset;
    s32 clearPatternSelector;
    WorldMapMiniTilemapResourceView *tilemapResource;
    s32 selectedAreaMappedGroupFlag;

    worldData = Auction_GetSavedState();
    selectedAreaMappedGroupFlag = Auction_TestMappedAssignmentGroupFlag(SaveData_GetByteVariable(0x16));
    WorldMapMini_DisableSpriteEntriesByKey(1);
    WorldMapMini_DestroyDetailTextObjects();
    id = (s32)gWorldMapMiniRuntimeState->tilemapResources[0].tilemapData;
    if (detailViewMode == 0) {
        tilemapResource = &gWorldMapMiniRuntimeState->tilemapResources[1];
    } else {
        WorldMapMini_BuildDetailValueSprites();
        tilemapResource = &gWorldMapMiniRuntimeState->tilemapResources[2];
    }
    {
        u16 sa;
        u16 sb;
        u16 sc;
        sa = 0;
        sb = sa;
        sc = sa;
        i = sa;
        detailTilemap = tilemapResource->tilemapData;
        goto c0;
    b0:
        {
            u8 *groupRecord;
            if (((s8 *)(worldData + gWorldMapMiniRuntimeState->areaGroupIndex * 5 + 0x74))[i] == 0) goto d0;
            groupRecord = Auction_GetGroupRecord(((s8 *)(worldData + gWorldMapMiniRuntimeState->areaGroupIndex * 5 + 0x74))[i]);
            sa = (u16)(sa + groupRecord[5]);
            sb = (u16)(sb + groupRecord[4]);
            sc = (u16)(sc + groupRecord[3]);
        }
        i++;
    c0:
        if (i < 5) goto b0;
    d0:
        WorldMapMini_WriteTwoDigitTiles(detailTilemap, 0x10, 3, sa);
        WorldMapMini_WriteTwoDigitTiles(detailTilemap, 0x16, 3, sb);
        WorldMapMini_WriteTwoDigitTiles(detailTilemap, 0x1c, 3, sc);
    }
    assignmentGroupFlagMaskOne = Auction_GetAssignmentGroupFlagMaskOne(gWorldMapMiniRuntimeState->areaGroupIndex);
    {
        u32 textId = WorldMapMini_CreateTileText(0x3e91, 2, 3);
        gWorldMapMiniRuntimeState->detailTextIds[gWorldMapMiniRuntimeState->detailTextCount++] = textId;
    }
    i = 1;
    goto c1;
b1:
    WorldMapMini_CopyDetailRowTemplateTiles((u16 *)id, i);
    i++;
c1:
    if (i < 4) goto b1;
    i = 0;
    goto c2;
b2:
    if (((s8 *)(worldData + gWorldMapMiniRuntimeState->areaGroupIndex * 5 + 0x74))[i] == 0) goto c3;
    i++;
c2:
    if (i < 5) goto b2;
    goto c3;
b3:
    WorldMapMini_FillDetailRowFromTemplateCell((u16 *)id, i);
    i++;
c3:
    if (i < 4) goto b3;
    i = 0;
    if (assignmentGroupFlagMaskOne == 0) {
        goto c4;
    b4:
        *(u16 *)((u8 *)detailTilemap + ((i + 0xa2) << 1)) = (i + 0x210) | 0x5000;
        *(u16 *)((u8 *)detailTilemap + ((i + 0xc2) << 1)) = (i + 0x230) | 0x5000;
        i++;
    c4:
        if (i < 8) goto b4;
        i = 0;
        goto c5;
    b5:
        *(u16 *)((u8 *)detailTilemap + ((i + 0xb1) << 1)) = (i + 0x258) | 0x5000;
        *(u16 *)((u8 *)detailTilemap + ((i + 0xd1) << 1)) = (i + 0x278) | 0x5000;
        i++;
    c5:
        if (i < 8) goto b5;
    } else {
        goto c6;
    b6:
        *(u16 *)((u8 *)detailTilemap + ((i + 0xa2) << 1)) = (i + 0x250) | 0x5000;
        *(u16 *)((u8 *)detailTilemap + ((i + 0xc2) << 1)) = (i + 0x270) | 0x5000;
        i++;
    c6:
        if (i < 8) goto b6;
        i = 0;
        goto c7;
    b7:
        *(u16 *)((u8 *)detailTilemap + ((i + 0xb1) << 1)) = (i + 0x218) | 0x5000;
        *(u16 *)((u8 *)detailTilemap + ((i + 0xd1) << 1)) = (i + 0x238) | 0x5000;
        i++;
    c7:
        if (i < 8) goto b7;
    }
    WorldMapMini_UpdateDetailRowPalettes();
    clearPatternSelector = -1;
    i = 0;
    goto c8;
b8:
    v = ((s8 *)(worldData + gWorldMapMiniRuntimeState->areaGroupIndex * 5 + 0x74))[i];
    if (v == 0) goto d8;
    {
        s32 labelTileX;
        u32 x;
        u32 labelMessageId;
        if (assignmentGroupFlagMaskOne == 0) {
            x = v + 0xfa0;
            labelTileX = 3;
        } else {
            x = ((u16 *)worldData)[v + 0x16] + 0x2af8;
            labelTileX = 5;
        }
        labelMessageId = x;
        rowTileOffset = i * 4;
        x = (u32)gWorldMapMiniRuntimeState;
        ((WorldMapMiniDetailStateView *)x)->detailTextIds[((WorldMapMiniDetailStateView *)x)->detailTextCount] = WorldMapMini_CreateTileText(labelMessageId, labelTileX, rowTileOffset + 7);
        gWorldMapMiniRuntimeState->detailTextCount++;
    }
    id = Auction_GetAssignedBidder(v);
    if (id == 0x20 || (assignmentGroupFlagMaskOne != 0 && Auction_TestMappedAssignmentGroupFlag(v) == 0 && ((WorldMapMiniWorldStateView *)worldData)->b0)) {
        id = 0x32e8;
        WorldMapMini_Write2x3TilePattern(detailTilemap, 0, rowTileOffset + 7, 0);
    } else {
        id = id + 0x32c8;
        WorldMapMini_Write2x3TilePattern(detailTilemap, 0, rowTileOffset + 7, clearPatternSelector);
    }
    if (assignmentGroupFlagMaskOne != 0) {
        v = i * 4;
        WorldMapMini_Write2x3TilePattern(detailTilemap, 0, v + 7, 0);
        WorldMapMini_Write2x2TilePattern(detailTilemap, 3, v + 7, i, gWorldMapMiniRuntimeState->f5cc[i]);
    }
    if (detailViewMode == 0) {
        if (((WorldMapMiniWorldStateView *)worldData)->b0 && assignmentGroupFlagMaskOne != 0) {
            if (selectedAreaMappedGroupFlag == 0) id = 0x3ea2;
        }
        { WorldMapMiniDetailStateView *rowTextState = gWorldMapMiniRuntimeState; rowTextState->detailTextIds[rowTextState->detailTextCount] = WorldMapMini_CreateTileTextWithCenterFlag(id, 0x13, rowTileOffset + 7, 0); }
        gWorldMapMiniRuntimeState->detailTextCount++;
    }
    i++;
c8:
    if (i < 5) goto b8;
d8:
    v = 0;
    id = -1;
    goto c9;
b9:
    WorldMapMini_Write2x3TilePattern(detailTilemap, v, i * 4 + 7, id);
    i++;
c9:
    if (i < 4) goto b9;
    id = 0;
    v = SaveData_GetByteVariable(0x16);
    switch (v) {
    case 2:
        id = 0x3ea3;
        break;
    case 5:
        id = 0x3ea4;
        break;
    case 9:
        id = 0x3ea5;
        break;
    case 10:
        id = 0x3ea6;
        break;
    case 0x11:
        id = 0x3ea7;
        break;
    }
    if (id != 0) {
        { WorldMapMiniDetailStateView *headingTextState = gWorldMapMiniRuntimeState; headingTextState->detailTextIds[headingTextState->detailTextCount] = WorldMapMini_CreateTileTextWithCenterFlag(id, 0, 0, 1); }
        gWorldMapMiniRuntimeState->detailTextCount++;
    }
    if (tilemapResource->tilemapByteCount == 0) {
        MenuGraphics_QueueSubBgTilemap(tilemapResource, 2);
    } else {
        MenuGraphics_QueueSubBgTilemapUpdate(tilemapResource, 2);
    }
    if (gWorldMapMiniRuntimeState->tilemapResources[0].tilemapByteCount == 0) {
        MenuGraphics_QueueSubBgTilemap(&gWorldMapMiniRuntimeState->tilemapResources[0], 0);
    } else {
        MenuGraphics_QueueSubBgTilemapUpdate(&gWorldMapMiniRuntimeState->tilemapResources[0], 0);
    }
}
