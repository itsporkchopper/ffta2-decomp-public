#include "types.h"
typedef struct ActorRefreshTileSearchRequestPrefix { u8 pad0[0x12]; u8 startTileX; u8 startTileY; } ActorRefreshTileSearchRequestPrefix;
typedef struct ActorResourceRefreshPrefixView {
    struct ActorResourceRefreshPrefixView *next;
    u8 pad4[0xbc];
    ActorRefreshTileSearchRequestPrefix *tileSearchRequest;
    u8 pad_c4[0x20];
    void *paletteBuffer;
    u32 sourcePaletteAddress;
    u16 paletteSizeBytes;
} ActorResourceRefreshPrefixView;
typedef struct { u8 pad[0x25a0]; ActorResourceRefreshPrefixView *actorListHead; void *spriteAnimationManager; } ActorResourceRefreshManagerPrefixView;
extern void *Mem_AllocHeap5(u32 allocationSize);
extern void MI_CpuCopy8(void *source, void *destination, u32 byteCount);
extern void Mem_Free(void *allocation);
extern void Battle_CancelTileSearchRequest(void *request);
extern void SpriteAnim_CompactResourceBuffers(void *spriteAnimationManager, u32 a);
extern void UnitActor_PreparePaletteBuffer(void *actorManager, ActorResourceRefreshPrefixView *actor);
extern void Map_GetTileDimensions(u8 *widthOut, u8 *heightOut);
extern ActorRefreshTileSearchRequestPrefix *Battle_AllocateTileSearchRequest(u32 mapWidth, u32 mapHeight);
extern u32 UnitActor_GetUnit(ActorResourceRefreshPrefixView *actor);
extern void Battle_InitializeTileSearchRequestFromUnit(ActorRefreshTileSearchRequestPrefix *request, u32 unit);
extern u32 Unit_GetBattleSlotProperty(u32 unit, u32 propertyId);
extern void Battle_EnqueueTileSearchRequest(ActorRefreshTileSearchRequestPrefix *request);
#pragma opt_lifetimes off
void UnitActorManager_RefreshActorResources(ActorResourceRefreshManagerPrefixView *actorManager, u32 arg)
{
    void *temporaryPaletteBuffer;
    ActorResourceRefreshPrefixView *actor;
    u8 mapDimensions[2];
    actor = actorManager->actorListHead;
    goto c1;
b1:
    if (actor->paletteBuffer != 0) {
        temporaryPaletteBuffer = Mem_AllocHeap5(actor->paletteSizeBytes);
        MI_CpuCopy8(actor->paletteBuffer, temporaryPaletteBuffer, actor->paletteSizeBytes);
        Mem_Free(actor->paletteBuffer);
        actor->paletteBuffer = temporaryPaletteBuffer;
        actor->sourcePaletteAddress = 0;
    }
    if (actor->tileSearchRequest != 0) {
        Battle_CancelTileSearchRequest(actor->tileSearchRequest);
        Mem_Free(actor->tileSearchRequest);
        actor->tileSearchRequest = 0;
    }
    actor = actor->next;
c1:
    if (actor != 0) goto b1;
    SpriteAnim_CompactResourceBuffers(actorManager->spriteAnimationManager, arg);
    actor = actorManager->actorListHead;
    goto c2;
b2:
    if (actor->paletteBuffer != 0) {
        Mem_Free(actor->paletteBuffer);
        actor->paletteBuffer = 0;
    }
    UnitActor_PreparePaletteBuffer(actorManager, actor);
    actor = actor->next;
c2:
    if (actor != 0) goto b2;
    actor = actorManager->actorListHead;
    goto c3;
b3:
    if (actor->tileSearchRequest != 0) {
        Mem_Free(actor->tileSearchRequest);
        actor->tileSearchRequest = 0;
        Map_GetTileDimensions(&mapDimensions[1], &mapDimensions[0]);
        actor->tileSearchRequest = Battle_AllocateTileSearchRequest(mapDimensions[1], mapDimensions[0]);
        Battle_InitializeTileSearchRequestFromUnit(actor->tileSearchRequest, UnitActor_GetUnit(actor));
        actor->tileSearchRequest->startTileX = Unit_GetBattleSlotProperty(UnitActor_GetUnit(actor), 0x2e);
        actor->tileSearchRequest->startTileY = Unit_GetBattleSlotProperty(UnitActor_GetUnit(actor), 0x2f);
        Battle_EnqueueTileSearchRequest(actor->tileSearchRequest);
    }
    actor = actor->next;
c3:
    if (actor != 0) goto b3;
}
