#include "types.h"
extern void Auction_AllocateSpriteReadBuffer(s32);
extern void Auction_AllocateSpritePrimaryBuffer(s32);
extern void Auction_AllocateSpriteWorkBuffer(s32);
extern void Auction_NoOpSpritePositionUpdate(void);
extern void Auction_AllocateSpriteTexture(s32);
extern void Auction_AllocateSpritePalette(s32);
extern void Auction_FreeSpriteTexture(const char *, ...);
extern void Auction_FreeSpritePalette(const char *, ...);
extern void Auction_UpdateSpriteSystemTask(void *);
extern void Auction_DrawSpriteSystemTask(void *);
extern void SpriteResource_InitCacheBlocking(u8 *a, void *b, void *c, void *d, void *e);
extern void SpriteAnim_InitManager(u8 *a, u8 *b);
extern u32 *Task_Create(u32 a, void *f, u32 b, u32 c);
extern u8 *gAuctionSpriteSystem;
void Auction_InitSpriteSystemTask(u8 *task) {
    u8 *spriteSystem = *(u8 **)(task + 8);
    u32 *t;
    SpriteResource_InitCacheBlocking(spriteSystem, task, Auction_AllocateSpritePrimaryBuffer, Auction_AllocateSpriteWorkBuffer, Auction_AllocateSpriteReadBuffer);
    SpriteAnim_InitManager(spriteSystem + 0x1ec + 0x3c00, spriteSystem);
    *(u32 *)(spriteSystem + 0x9000 + 0xd94) |= 4;
    *(void **)(spriteSystem + 0x9000 + 0xda0) = Auction_NoOpSpritePositionUpdate;
    *(void **)(spriteSystem + 0x9000 + 0xda4) = Auction_AllocateSpriteTexture;
    *(void **)(spriteSystem + 0x9000 + 0xda8) = Auction_AllocateSpritePalette;
    *(void **)(spriteSystem + 0x9000 + 0xdac) = Auction_FreeSpriteTexture;
    *(void **)(spriteSystem + 0x9000 + 0xdb0) = Auction_FreeSpritePalette;
    *(u32 **)(spriteSystem + 0xa000 + 0x4dc) = Task_Create(6, Auction_UpdateSpriteSystemTask, 0, 0xa7);
    *(u32 **)(spriteSystem + 0xa000 + 0x4e0) = Task_Create(6, Auction_DrawSpriteSystemTask, 0, 0xae);
    (*(u32 **)(spriteSystem + 0xa000 + 0x4dc))[2] = (u32)spriteSystem;
    (*(u32 **)(spriteSystem + 0xa000 + 0x4e0))[2] = (u32)spriteSystem;
    gAuctionSpriteSystem = spriteSystem;
}
