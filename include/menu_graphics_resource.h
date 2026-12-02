#ifndef FFTA2_MENU_GRAPHICS_RESOURCE_H
#define FFTA2_MENU_GRAPHICS_RESOURCE_H

#include "oam_sprite.h"
#include "system_data.h"

/*
 * Sub-display graphics resources: one packed file of the menu NC pak each
 * (MenuGraphics_BeginResourceLoad.c:13-27 opens it into fileHandle and
 * reads it into readBuffer), unpacked by a MenuGraphics_Finish*Load and
 * queued for VRAM by a MenuGraphics_Queue*. Owners clear a resource and
 * set its offset to -1 and its heap id to 5 before the load
 * (AuctionSub_BeginBgResourceLoads.c:13-51, Auction_BeginMainGraphicsLoad.c:14-32);
 * the clear sizes are the struct sizes.
 *
 * Palette and sprite loaders test the heap-id flag as a word mask
 * (MenuGraphics_FinishResourceLoad.c:15, MenuGraphics_FinishSpriteLoad.c:24).
 * The other loaders use bitfields for allocation choices
 * (MenuGraphics_FinishTilemapLoad.c:17-18, :26-31;
 * MenuGraphics_FinishCharacterLoad.c:21-26).
 */

#define MENU_GRAPHICS_PALETTE_RESOURCE_SIZE 0x24
#define MENU_GRAPHICS_CHARACTER_RESOURCE_SIZE 0x24
#define MENU_GRAPHICS_TILEMAP_RESOURCE_SIZE 0x28
#define MENU_GRAPHICS_SPRITE_RESOURCE_SIZE 0x28

/* Cleared 0x24: AuctionSub_BeginBgResourceLoads.c:14. */
typedef struct MenuGraphicsPaletteResource {
    u32 fileHandle;                 /* 0x00 MenuGraphics_FinishResourceLoad.c:11,18-19 */
    u8 *readBuffer;                 /* 0x04 freed MenuGraphics_FinishResourceLoad.c:26-27 */
    u32 unk_08;                     /* 0x08 file word 0: MenuGraphics_FinishResourceLoad.c:20 */
    u32 unk_0c;                     /* 0x0c file word 1: MenuGraphics_FinishResourceLoad.c:21 */
    u32 paletteByteCount;           /* 0x10 MenuGraphics_FinishResourceLoad.c:22 */
    u8 *paletteData;                /* 0x14 MenuGraphics_FinishResourceLoad.c:23, MenuGraphics_QueueSubBgPalette.c:9 */
    s32 paletteOffset;              /* 0x18 -1 until queued: MenuGraphics_QueueSubBgPalette.c:5-8 */
    u32 heapId;                     /* 0x1c used when flags bit0: MenuGraphics_FinishResourceLoad.c:15-16 */
    u32 flags;                      /* 0x20 bit0 heapId valid: MenuGraphics_FinishResourceLoad.c:15 */
} MenuGraphicsPaletteResource;
SYSTEM_DATA_ASSERT_SIZE(MenuGraphicsPaletteResource, MENU_GRAPHICS_PALETTE_RESOURCE_SIZE);

/* Cleared 0x24: AuctionSub_BeginBgResourceLoads.c:26. */
typedef struct MenuGraphicsCharacterResource {
    u32 fileHandle;                 /* 0x00 MenuGraphics_FinishCharacterLoad.c:12,15-16 */
    u8 *readBuffer;                 /* 0x04 freed MenuGraphics_FinishCharacterLoad.c:30-31 */
    u32 unk_08;                     /* 0x08 file word 0: MenuGraphics_FinishCharacterLoad.c:17 */
    u32 unk_0c;                     /* 0x0c file word 1: MenuGraphics_FinishCharacterLoad.c:18 */
    u32 unk_10;                     /* 0x10 file word 2: MenuGraphics_FinishCharacterLoad.c:19 */
    u32 characterByteCount;         /* 0x14 MenuGraphics_FinishCharacterLoad.c:20, MenuGraphics_QueueSubBgCharacters.c:9 */
    u8 *characterData;              /* 0x18 MenuGraphics_FinishCharacterLoad.c:21-28 */
    s32 characterOffset;            /* 0x1c -1 until queued: MenuGraphics_QueueSubBgCharacters.c:6-9 */
    u32 allocByCategory : 1;        /* 0x20 bit0 MenuGraphics_FinishCharacterLoad.c:21 */
    u32 allocStagingBuffer : 1;     /*      bit1 MenuGraphics_FinishCharacterLoad.c:23 */
} MenuGraphicsCharacterResource;
SYSTEM_DATA_ASSERT_SIZE(MenuGraphicsCharacterResource, MENU_GRAPHICS_CHARACTER_RESOURCE_SIZE);

/* Cleared 0x28: AuctionSub_BeginBgResourceLoads.c:29. */
typedef struct MenuGraphicsTilemapResource {
    u32 fileHandle;                 /* 0x00 MenuGraphics_FinishTilemapLoad.c:13,20-21 */
    u8 *readBuffer;                 /* 0x04 freed MenuGraphics_FinishTilemapLoad.c:35-36 */
    u32 unk_08;                     /* 0x08 file word 0: MenuGraphics_FinishTilemapLoad.c:22 */
    u32 unk_0c;                     /* 0x0c file word 1: MenuGraphics_FinishTilemapLoad.c:23 */
    u32 unk_10;                     /* 0x10 file word 2: MenuGraphics_FinishTilemapLoad.c:24 */
    u32 tilemapByteCount;           /* 0x14 MenuGraphics_FinishTilemapLoad.c:25, MenuGraphics_QueueSubBgTilemap.c:9 */
    u8 *tilemapData;                /* 0x18 MenuGraphics_FinishTilemapLoad.c:26-33 */
    s32 screenOffset;               /* 0x1c -1 until queued: MenuGraphics_QueueSubBgTilemap.c:5-8 */
    u32 heapId;                     /* 0x20 used when useHeapId: MenuGraphics_FinishTilemapLoad.c:17-18 */
    u32 useHeapId : 1;              /* 0x24 bit0 also retains tilemapData after upload (MenuGraphics_UploadSubBgTilemap.c:31-33) */
    u32 allocByCategory : 1;        /*      bit1 MenuGraphics_FinishTilemapLoad.c:26 */
    u32 allocFromResourceHeap : 1;  /*      bit2 MenuGraphics_FinishTilemapLoad.c:28 */
} MenuGraphicsTilemapResource;
SYSTEM_DATA_ASSERT_SIZE(MenuGraphicsTilemapResource, MENU_GRAPHICS_TILEMAP_RESOURCE_SIZE);

/* A sprite list header (8 bytes): MenuGraphics_FinishSpriteLoad.c:31-32. */
typedef struct MenuGraphicsSpriteList {
    u8 spriteCount;                 /* 0x00 MenuGraphics_FinishSpriteLoad.c:39 */
    u8 unk_01[3];                   /* 0x01 */
    OamSpritePart *sprites;         /* 0x04 16-byte runtime sprites: MenuGraphics_FinishSpriteLoad.c:40-44 */
} MenuGraphicsSpriteList;
SYSTEM_DATA_ASSERT_SIZE(MenuGraphicsSpriteList, 8);

/* Cleared 0x28: AuctionSub_Initialize.c:70. */
typedef struct MenuGraphicsSpriteResource {
    u32 fileHandle;                 /* 0x00 MenuGraphics_FinishSpriteLoad.c:20,27-28 */
    u8 *readBuffer;                 /* 0x04 freed MenuGraphics_FinishSpriteLoad.c:62-63 */
    u32 listCount;                  /* 0x08 MenuGraphics_FinishSpriteLoad.c:29 */
    MenuGraphicsSpriteList *lists;  /* 0x0c MenuGraphics_FinishSpriteLoad.c:31; AuctionSub_DrawSpriteEntries.c:22 */
    u32 unk_10;                     /* 0x10 file word after the lists: MenuGraphics_FinishSpriteLoad.c:57 */
    u32 textureByteCount;           /* 0x14 MenuGraphics_FinishSpriteLoad.c:58 */
    u8 *textureData;                /* 0x18 MenuGraphics_FinishSpriteLoad.c:59-60 */
    s32 textureOffset;              /* 0x1c -1 until queued: MenuGraphics_QueueSubObjTextures.c:6-10 */
    u32 heapId;                     /* 0x20 used when flags bit0: MenuGraphics_FinishSpriteLoad.c:24-25 */
    u32 flags;                      /* 0x24 bit0 heapId valid: MenuGraphics_FinishSpriteLoad.c:24 */
} MenuGraphicsSpriteResource;
SYSTEM_DATA_ASSERT_SIZE(MenuGraphicsSpriteResource, MENU_GRAPHICS_SPRITE_RESOURCE_SIZE);

#endif
