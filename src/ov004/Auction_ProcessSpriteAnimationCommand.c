#include "types.h"
typedef struct Node Node;
struct Node { Node *next; u32 pad4; u32 inUse; u32 animationId; u8 *animation; };
typedef struct { u8 pad[0x10]; u32 flags; u16 animationId; u16 direction; } Cmd;
typedef struct { u8 pad[0x38]; u16 resourceId; u16 f3a; u8 key[0x54]; Node *commands; Node *cachedSprites; Node *currentSpriteEntry; } Ctx;
extern Node *Auction_FindOrRecycleSpriteCacheEntry(u8 *a, Ctx *c);
extern Node *List_FindByKey(Node *l, u32 k);
extern Node *List_Remove(Node *l, void *k);
extern Node *List_Prepend(Node *l, void *k);
extern void SpriteAnim_SetDirection(u8 *o, u32 v);
extern void SpriteAnim_SetFrame(u8 *o, u32 v);
extern void SpriteAnim_SetPaused(u8 *o, u32 v);
extern BOOL SpriteAnim_AreResourcesReady(u8 *o);
extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern u8 *SpriteAnim_Create(u8 *a, u32 b, u32 c, u32 d, u32 e);
extern void SpriteAnim_AddToActiveList(u8 *a, u8 *o);
extern void SpriteAnim_TransferRenderState(u8 *a, u8 *o1, u8 *o2);
static inline BOOL bit2(u32 x) { return (x & 2) != 0; }
BOOL Auction_ProcessSpriteAnimationCommand(u8 *spriteSystem, Ctx *context, Cmd *command) {
    Node *cacheEntry;
    if (context->currentSpriteEntry != 0) {
        context->currentSpriteEntry->animation[0x5b] = context->f3a;
        if (context->currentSpriteEntry->animationId == command->animationId) {
            if (context->currentSpriteEntry->animation[0x142] != command->direction) {
                SpriteAnim_SetDirection(context->currentSpriteEntry->animation, command->direction & 0xff);
                return 0;
            }
            SpriteAnim_SetFrame(context->currentSpriteEntry->animation, 0);
            SpriteAnim_SetPaused(context->currentSpriteEntry->animation, (command->flags & 1) ? 1 : 0);
            *(u32 *)(context->currentSpriteEntry->animation + 0x144) &= ~0x400;
            if (((command->flags & 2) ? 1 : 0) != 0) {
                *(u32 *)(context->currentSpriteEntry->animation + 0x144) |= 0x400;
            }
            return SpriteAnim_AreResourcesReady(context->currentSpriteEntry->animation);
            return 0;
        }
    }
    cacheEntry = List_FindByKey(context->cachedSprites, command->animationId);
    if (cacheEntry == 0) {
        cacheEntry = Auction_FindOrRecycleSpriteCacheEntry(spriteSystem, context);
        MI_CpuFill8(cacheEntry, 0, 0x14);
        cacheEntry->inUse = cacheEntry->inUse + 1;
        context->cachedSprites = List_Prepend(context->cachedSprites, cacheEntry);
        cacheEntry->animationId = command->animationId;
        cacheEntry->animation = SpriteAnim_Create(spriteSystem + 0x1ec + 0x3c00, context->resourceId, command->animationId, 1, 0);
        SpriteAnim_SetDirection(cacheEntry->animation, command->direction & 0xff);
        cacheEntry->animation[0x142] = command->direction;
        SpriteAnim_AddToActiveList(spriteSystem + 0x1ec + 0x3c00, cacheEntry->animation);
    }
    cacheEntry->animation[0x5b] = context->f3a;
    if (context->currentSpriteEntry != 0) {
        *(u32 *)(context->currentSpriteEntry->animation + 0x144) &= ~1;
        SpriteAnim_TransferRenderState(spriteSystem + 0x1ec + 0x3c00, cacheEntry->animation, context->currentSpriteEntry->animation);
    }
    context->currentSpriteEntry = cacheEntry;
    *(u32 *)(cacheEntry->animation + 0x144) |= 1;
    SpriteAnim_SetDirection(context->currentSpriteEntry->animation, command->direction & 0xff);
    context->cachedSprites = List_Remove(context->cachedSprites, context->currentSpriteEntry);
    context->cachedSprites = List_Prepend(context->cachedSprites, context->currentSpriteEntry);
    if (List_FindByKey(*(Node **)(context->currentSpriteEntry->animation + 0x150), (u32)context->key) == 0) {
        *(Node **)(context->currentSpriteEntry->animation + 0x150) = List_Prepend(*(Node **)(context->currentSpriteEntry->animation + 0x150), context->key);
    }
    return 0;
}
