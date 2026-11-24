#include "types.h"
extern void Auction_ProcessSpriteCommandQueues(u8 *a);
extern void SpriteResource_PurgeUnusedGraphics(u8 *a);
extern void SpriteResource_UpdateLoads(u8 *a);
extern void SpriteAnim_UpdateAll(u8 *a);
void Auction_UpdateSpriteSystemTask(u8 *task) {
    u8 *spriteSystem = *(u8 **)(task + 8);
    Auction_ProcessSpriteCommandQueues(spriteSystem);
    SpriteResource_PurgeUnusedGraphics(spriteSystem);
    SpriteResource_UpdateLoads(spriteSystem);
    SpriteAnim_UpdateAll(spriteSystem + 0x1ec + 0x3c00);
}
