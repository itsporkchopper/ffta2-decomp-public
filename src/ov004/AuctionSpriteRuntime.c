#include "auction_state.h"

AuctionSpriteSystem *gAuctionSpriteSystem;

void Auction_ReleaseSpriteContext(AuctionSpriteContext *context);
extern void *Auction_AllocateSpritePrimaryBuffer(s32 byteCount);
extern void MI_CpuFill8(void *destination, u32 fillByte, u32 byteCount);
extern u32 *Task_Create(u32 heapId, u32 entryPoint, s32 stackByteCount, s16 taskId);

extern void Auction_AllocateSpriteReadBuffer(s32);
extern void Auction_AllocateSpriteWorkBuffer(s32);
extern void Auction_NoOpSpritePositionUpdate(void);
extern void Auction_AllocateSpriteTexture(s32);
extern void Auction_AllocateSpritePalette(s32);
extern void Auction_FreeSpriteTexture(const char *, ...);
extern void Auction_FreeSpritePalette(const char *, ...);
extern void Auction_UpdateSpriteSystemTask(void *);
extern void Auction_DrawSpriteSystemTask(void *);
extern void SpriteResource_InitCacheBlocking(SpriteResourceCache *cache, void *task, void *allocPrimaryBuffer, void *allocFallbackBuffer, void *allocReadBuffer);
extern void SpriteAnim_InitManager(SpriteAnimManager *manager, SpriteResourceCache *cache);
void Auction_InitSpriteSystemTask(u8 *task) {
    AuctionSpriteSystem *spriteSystem = *(AuctionSpriteSystem **)(task + 8);
    u32 *t;
    SpriteResource_InitCacheBlocking(&spriteSystem->resourceCache, task, Auction_AllocateSpritePrimaryBuffer, Auction_AllocateSpriteWorkBuffer, Auction_AllocateSpriteReadBuffer);
    SpriteAnim_InitManager(&spriteSystem->spriteAnimManager, &spriteSystem->resourceCache);
    spriteSystem->spriteAnimManager.managerFlags |= 4;
    spriteSystem->spriteAnimManager.positionUpdateCallback = (u32)Auction_NoOpSpritePositionUpdate;
    spriteSystem->spriteAnimManager.allocTexture = (s32 (*)(s32))Auction_AllocateSpriteTexture;
    spriteSystem->spriteAnimManager.allocPalette = (s32 (*)(s32))Auction_AllocateSpritePalette;
    spriteSystem->spriteAnimManager.freeTexture = (u32 (*)(void *))Auction_FreeSpriteTexture;
    spriteSystem->spriteAnimManager.freePalette = (u32 (*)(void *))Auction_FreeSpritePalette;
    spriteSystem->updateTask = Task_Create(6, (u32)Auction_UpdateSpriteSystemTask, 0, 0xa7);
    spriteSystem->drawTask = Task_Create(6, (u32)Auction_DrawSpriteSystemTask, 0, 0xae);
    spriteSystem->updateTask[2] = (u32)spriteSystem;
    spriteSystem->drawTask[2] = (u32)spriteSystem;
    gAuctionSpriteSystem = spriteSystem;
}

void Auction_CreateSpriteSystem(void) {
    AuctionSpriteSystem *spriteSystem;
    gAuctionSpriteSystem = 0;
    spriteSystem = Auction_AllocateSpritePrimaryBuffer(0xa4e4);
    MI_CpuFill8(spriteSystem, 0, 0xa4e4);
    Task_Create(6, (u32)Auction_InitSpriteSystemTask, 0x1000, 0xa7)[2] = (u32)spriteSystem;
}

BOOL Auction_IsSpriteSystemReady(void) {
    return gAuctionSpriteSystem != 0;
}

extern void SpriteAnim_FreeManager(SpriteAnimManager *manager);
extern void SpriteResource_FreeCache(SpriteResourceCache *cache);
extern void Task_Kill(u32 task);
extern void Mem_Free(void *ptr);
void Auction_DestroySpriteSystem(void) {
    AuctionSpriteContext *context;
    AuctionSpriteContext *nextContext;
    if (gAuctionSpriteSystem == 0) return;
    context = gAuctionSpriteSystem->contextList;
    goto cond;
body:
    nextContext = context->next;
    Auction_ReleaseSpriteContext(context);
    context = nextContext;
cond:
    if (context != 0) goto body;
    SpriteAnim_FreeManager(&gAuctionSpriteSystem->spriteAnimManager);
    SpriteResource_FreeCache(&gAuctionSpriteSystem->resourceCache);
    Task_Kill((u32)gAuctionSpriteSystem->updateTask);
    Task_Kill((u32)gAuctionSpriteSystem->drawTask);
    Mem_Free(gAuctionSpriteSystem);
    gAuctionSpriteSystem = 0;
}

#pragma push
#pragma opt_strength_reduction off
AuctionSpriteContext *Auction_FindFreeSpriteContext(AuctionSpriteSystem *spriteSystem) {
    u32 contextIndex = 0;
    goto cond;
body:
    if (spriteSystem->contexts[contextIndex].useCount == 0) return &spriteSystem->contexts[contextIndex];
    contextIndex++;
cond:
    if (contextIndex < 8) goto body;
    return 0;
}
#pragma pop

extern void *List_Prepend(void *head, void *node);
AuctionSpriteContext *Auction_CreateSpriteContext(u32 resourceId, u32 paletteIndexOffset) {
    AuctionSpriteContext *context = Auction_FindFreeSpriteContext(gAuctionSpriteSystem);
    if (context != 0) {
        MI_CpuFill8(context, 0, 0x9c);
        context->useCount = context->useCount + 1;
        context->self = context;
        context->instance.flags = 1;
        context->instance.alpha = 0x1f;
        context->instance.scaleX = 0x1000;
        context->instance.scaleY = 0x1000;
        context->instance.color = 0x8000 - 1;
        context->paletteIndexOffset = paletteIndexOffset;
        context->resourceId = resourceId;
        context->instance.key = &context->instance;
        gAuctionSpriteSystem->contextList = List_Prepend(gAuctionSpriteSystem->contextList, context);
    }
    return context;
}

extern void *List_Remove(void *l, void *k);
extern void SpriteAnim_Release(SpriteAnimManager *manager, SpriteAnimation *animation);
void Auction_ReleaseSpriteContext(AuctionSpriteContext *context) {
    AuctionSpriteCommand *command;
    AuctionSpriteCommand *nextCommand;
    AuctionSpriteCacheEntry *entry;
    context->useCount = context->useCount - 1;
    if (context->useCount > 0) return;
    gAuctionSpriteSystem->contextList = List_Remove(gAuctionSpriteSystem->contextList, context);
    command = context->commands;
    goto c1;
b1:
    nextCommand = command->next;
    command->inUse = 0;
    context->commands = List_Remove(context->commands, command);
    command = nextCommand;
c1:
    if (command != 0) goto b1;
    entry = context->cachedSprites;
    goto c2;
b2:
    SpriteAnim_Release(&gAuctionSpriteSystem->spriteAnimManager, entry->animation);
    entry = context->cachedSprites = List_Remove(context->cachedSprites, entry);
c2:
    if (entry != 0) goto b2;
}

#pragma push
#pragma opt_strength_reduction off
AuctionSpriteCommand *Auction_FindFreeSpriteCommand(AuctionSpriteSystem *spriteSystem) {
    u32 commandIndex = 0;
    goto cond;
body:
    if (spriteSystem->commands[commandIndex].inUse == 0) return &spriteSystem->commands[commandIndex];
    commandIndex++;
cond:
    if (commandIndex < 0x18) goto body;
    return 0;
}
#pragma pop

extern void *List_Append(void *l, void *k);
void Auction_QueueSpriteAnimationCommand(AuctionSpriteContext *context, u32 animationId, u32 direction, u32 flagA, u32 flagB) {
    AuctionSpriteCommand *command = Auction_FindFreeSpriteCommand(gAuctionSpriteSystem);
    if (command == 0) return;
    MI_CpuFill8(command, 0, 0x18);
    command->inUse = command->inUse + 1;
    command->commandKind = 0;
    command->animationId = animationId;
    command->direction = direction;
    if (flagA != 0) command->flags |= 1;
    if (flagB != 0) command->flags |= 2;
    context->commands = List_Append(context->commands, command);
}

BOOL Auction_IsSpriteCommandQueueEmpty(AuctionSpriteContext *context) {
    return context->commands == 0;
}

void Auction_SetSpriteProjectedPosition(AuctionSpriteContext *context, u16 x, u16 y, u16 z) {
    context->instance.projectedXBits = x;
    context->instance.projectedYBits = y;
    context->instance.projectedZBits = z;
}

void Auction_SetSpritePolygonId(AuctionSpriteContext *context, u32 polygonId) {
    context->instance.polygonId = polygonId;
}

extern void Task_Pause(u32 o);
extern void Task_Resume(u32 o);
void Auction_SetSpriteUpdatesPaused(u32 pauseUpdates) {
    u32 updateTask = (u32)gAuctionSpriteSystem->updateTask;
    if (updateTask == 0) return;
    if (pauseUpdates != 0) {
        Task_Pause(updateTask);
    } else {
        Task_Resume(updateTask);
    }
}
