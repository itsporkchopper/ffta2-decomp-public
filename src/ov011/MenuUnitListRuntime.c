#include "party_menu_unit_sort.h"
#include "sprite_instance.h"
#include "sprite_resource.h"

typedef struct {
    u8 pad0[0x144];
    s8 selectedEntryIndex;
    s8 b145;
} MenuUnitSelectionAccess;

typedef struct {
    u8 pad0[0x144];
    s8 b144;
    s8 entryCount;
} MenuUnitCountAccess;

typedef struct {
    u8 pad0[8];
    u32 entries;
    u32 wc;
    u8 pad10[0x140 - 0x10];
    u32 w140;
} MenuUnitEntriesAccess;

typedef struct {
    u8 pad0[8];
    u32 w8;
    u32 extraEntry;
    u8 pad10[0x140 - 0x10];
    u32 w140;
} MenuUnitExtraEntryAccess;

typedef struct {
    u8 pad0[8];
    u32 w8;
    u32 wc;
    u8 pad10[0x140 - 0x10];
    u32 entryNoticeTrigger;
} MenuUnitNoticeTriggerAccess;

typedef struct {
    void *unit;
    SpriteInstance spriteInstance;
    SpriteAnimation *animation;
    u8 pad5c[0x6c - 0x5c];
    u16 animationId;
} MenuUnitSpriteEntryAccess;

typedef struct {
    u8 pad0[0x10];
    void *animationManager;
    u8 pad14[0x140 - 0x14];
    u32 entryNoticeTrigger;
} MenuUnitAnimationContextAccess;

typedef struct {
    u8 pad0[0x58];
    SpriteAnimation *animation;
    u8 pad5c[0x6c - 0x5c];
    u16 animationId;
} MenuUnitAnimationLoopEntryAccess;

typedef struct {
    u8 pad0[0xa];
    u16 flags;
} MenuUnitAnimationReleaseUnitAccess;

typedef struct {
    MenuUnitAnimationReleaseUnitAccess *unit;
    SpriteInstance spriteInstance;
    void *animation;
} MenuUnitAnimationReleaseEntryAccess;

typedef struct {
    u8 pad0[0x10];
    void *animationManager;
} MenuUnitAnimationReleaseRuntimeAccess;

typedef struct {
    void *unit;
    SpriteInstance spriteInstance;
    void *animation;
} MenuSpriteWhiteColorEntryAccess;

typedef struct {
    u8 pad0[4];
    SpriteInstance spriteInstance; u8 pad58[0x6e - 0x58];
    u8 tileX;
    u8 tileY;
} MenuUnitTilePositionEntryAccess;

typedef struct {
    void *unit;
    u8 pad4[0x58 - 4];
    SpriteAnimation *animation;
    u8 pad5c[0x6c - 0x5c];
    u16 animationId;
    u8 pad6e[0x70 - 0x6e];
} MenuSpriteEntryAccess;

typedef struct {
    u8 pad0[8];
    MenuSpriteEntryAccess *entries;
    u8 pad0c[4];
    void *animationManager;
    u8 pad14[0x145 - 0x14];
} MenuSpriteContextAccess;

typedef struct {
    u8 pad0[4];
    SpriteInstance projectionInstance;
    void *animation;
    u8 pad5c[0x70 - 0x5c];
} MenuUnitStagingEntryAccess;

typedef struct {
    u8 pad0[8];
    MenuUnitStagingEntryAccess *entries;
    u8 pad0c[0x145 - 0xc];
    u8 pad145[3];
    s8 tintCounter;
} MenuUnitTransferContextAccess;

typedef struct {
    u8 pad0[4];
    u8 projectionInstance[0x58 - 4];
    void *animation;
    u8 pad5c[0x70 - 0x5c];
} MenuSpritePaletteCopyEntryView;

typedef struct {
    u8 pad0[8];
    MenuSpritePaletteCopyEntryView *entries;
    u8 pad0c[4];
    void *animationManager;
    u8 pad14[4];
    void *paletteOverrideBuffer;
    u8 pad1c[0x145 - 0x1c];
    u8 pad145[3];
    s8 tintCounter;
} MenuSpritePaletteCopyRuntimePrefixView;

typedef struct {
    u8 pad0[0x58];
    void *animation;
} MenuUnitTintEntryAccess;

typedef struct {
    u8 pad0[0x10];
    void *animationManager;
    u8 pad14[4];
    void *paletteBuffer;
    u8 pad1c[0x148 - 0x1c];
    s8 tintCounter;
} MenuUnitTintContextAccess;

typedef struct {
    u16 lifecycleState;
} MenuUnitLifecycleAccess;

typedef struct {
    u8 templateId;
    u8 unitType;
    u8 lowerGrowthBound;
    u8 upperGrowthBound;
    u8 pad4[0x3c - 4];
} MenuUnitTemplateBoundsAccess;

typedef struct {
    u8 templateId;
    u8 unitType;
    u8 b2;
    u8 growthAdvanceLimit;
    u8 pad4[0x1c - 4];
} MenuUnitCreationConfigAccess;

typedef struct {
    u8 pad0[0x44];
    u16 equipmentItemIds[5];
} MenuUnitEquipmentSourcePrefixView;

typedef struct {
    MenuUnitEquipmentSourcePrefixView *unit;
    u8 pad4[0x5c - 4];
    u16 equipmentItemIdsSnapshot[5];
    u16 h66;
    u16 rAbilityIdSnapshot;
    u16 pAbilityIdSnapshot;
    u8 b6c;
    u8 b6d;
    u8 tileX;
    u8 tileY;
} MenuUnitListBuildEntryView;

typedef struct {
    u8 pad0[8];
    MenuUnitListBuildEntryView *entries;
    MenuUnitListBuildEntryView *extraEntry;
    void *animationManager;
    u8 pad14[4];
    void *paletteOverrideBuffer;
    u8 pad1c[0x24 - 0x1c];
    u8 constructedUnitStorage[0x144 - 0x24];
    s8 selectedEntryIndex;
    s8 entryCount;
    s8 spriteCreationCursor;
    s8 spriteCreationBatchSpan;
} MenuUnitListBuildContextPrefixView;

typedef struct {
    u8 pad0[0x70];
} MenuUnitEntryStrideAccess;

typedef struct {
    u8 pad0[8];
    MenuUnitEntryStrideAccess *entries;
    u8 pad0c[0x145 - 0xc];
    s8 entryCount;
    s8 creationCursor;
    s8 batchSpan;
} MenuUnitCreationBatchAccess;

typedef struct {
    u8 pad0[0x70];
} MenuUnitReleaseEntryStrideAccess;

typedef struct {
    u8 pad0[8];
    MenuUnitReleaseEntryStrideAccess *entries;
    u8 pad0c[0x18 - 0xc];
    void *paletteOverrideBuffer;
    u8 pad1c[0x145 - 0x1c];
    s8 entryCount;
} MenuUnitEntryStorageAccess;

typedef struct {
    s16 lifecycleState;
    u8 pad2[2];
    u8 commonBankMask;
    u8 pad5[0x1c - 5];
    s32 itemIconBankBufferAddress;
    void *musicPlayer;
} PartyMenuSceneLifecycleAccess;

typedef union {
    MenuUnitSelectionAccess selection;
    MenuUnitCountAccess count;
    MenuUnitEntriesAccess entryArray;
    MenuUnitExtraEntryAccess extraEntry;
    MenuUnitNoticeTriggerAccess noticeTrigger;
    MenuUnitAnimationContextAccess projectedAnimation;
    MenuUnitAnimationReleaseRuntimeAccess releasedAnimation;
    MenuSpriteContextAccess spriteAnimation;
    MenuUnitTransferContextAccess animationTransfer;
    MenuSpritePaletteCopyRuntimePrefixView paletteCopy;
    MenuUnitTintContextAccess paletteTint;
    MenuUnitLifecycleAccess lifecycle;
    MenuUnitListBuildContextPrefixView build;
    MenuUnitCreationBatchAccess creationBatch;
    MenuUnitEntryStorageAccess entryStorage;
    PartyMenuSceneLifecycleAccess sceneLifecycle;
    u8 storage[0x14c];
} MenuUnitListRuntimeStorage;

// linker-alias: gMenuConstructedUnit gMenuUnitListRuntimeHeader 0x24 .bss
// linker-alias: gMenuUnitListEntryNoticeTrigger gMenuUnitListRuntimeHeader 0x140 .bss
// linker-alias: gMenuUnitListSelectedEntryIndex gMenuUnitListRuntimeHeader 0x144 .bss
// linker-alias: gMenuUnitListEntryCount gMenuUnitListRuntimeHeader 0x145 .bss
// linker-alias: gMenuUnitListSpriteCreationCursor gMenuUnitListRuntimeHeader 0x146 .bss
// linker-alias: gMenuUnitListSpriteCreationBatchSpan gMenuUnitListRuntimeHeader 0x147 .bss
// linker-alias: gMenuSpritePaletteTintCounter gMenuUnitListRuntimeHeader 0x148 .bss
// linker-alias: gMenuUnitListRuntimeResetTail gMenuUnitListRuntimeHeader 0x149 .bss
MenuUnitListRuntimeStorage gMenuUnitListRuntimeHeader;

extern SpriteAnimation *SpriteAnim_Create(void *, u32, u32, s32, s32);
extern BOOL MenuSprites_IsResourceLoadQueueEmpty(void);
extern u32 Unit_GetProperty(void *, s32);

void MenuUnitSprite_UpdateWorldPositionFromTile(MenuUnitTilePositionEntryAccess *entry);

static inline BOOL MenuUnitSprite_HasUnitFlagMask(void *unit, u32 flagMask) {
    return (Unit_GetProperty(unit, 8) & flagMask) != 0;
}

s32 MenuUnitList_GetSelectedIndex(void) {
    return gMenuUnitListRuntimeHeader.selection.selectedEntryIndex;
}

s32 MenuUnitList_GetCount(void) {
    return gMenuUnitListRuntimeHeader.count.entryCount;
}

u32 MenuUnitList_GetEntries(void) {
    return gMenuUnitListRuntimeHeader.entryArray.entries;
}

u32 MenuUnitList_GetExtraEntry(void) {
    return gMenuUnitListRuntimeHeader.extraEntry.extraEntry;
}

u32 MenuUnitList_GetEntryNoticeTrigger(void) {
    return gMenuUnitListRuntimeHeader.noticeTrigger.entryNoticeTrigger;
}

extern s32 PartyMenu_GetEntryMode(void);
extern u32 Unit_GetProperty(void *, s32);
extern void SpriteInstance_InitForProjection(void *);
extern u32 Unit_GetDataProperty(void *, s32);
extern void SpriteAnim_AddToActiveList(void *, SpriteAnimation *);
extern void SpriteAnim_AttachInstance(SpriteAnimation *, void *);
extern void SpriteAnim_SetLayerPaletteOffset(SpriteAnimation *, s32, u32);
extern void SpriteInstance_SetColor(void *, u32);


void MenuUnitSprite_CreateProjectedAnimation(MenuUnitSpriteEntryAccess *entry) {
    MenuUnitAnimationContextAccess *runtimeAccess = &gMenuUnitListRuntimeHeader.projectedAnimation;
    u32 animationResourceId, paletteOffset;
    if (entry->animation != 0) return;
    entry->animationId = 0;
    if (PartyMenu_GetEntryMode() == 0) {
        if (!MenuUnitSprite_HasUnitFlagMask(entry->unit, 0x200) && MenuUnitSprite_HasUnitFlagMask(entry->unit, 0x2000)) {
            entry->animationId = 0x19;
            runtimeAccess->entryNoticeTrigger = 1;
        }
    } else if (PartyMenu_GetEntryMode() == 4) {
        if (MenuUnitSprite_HasUnitFlagMask(entry->unit, 0x8)) entry->animationId = 1;
    }
    SpriteInstance_InitForProjection(&entry->spriteInstance);
    animationResourceId = Unit_GetDataProperty(entry->unit, 0x53);
    paletteOffset = Unit_GetDataProperty(entry->unit, 0x57);
    entry->animation = SpriteAnim_Create(runtimeAccess->animationManager, animationResourceId, entry->animationId, 1, 0);
    SpriteAnim_AddToActiveList(runtimeAccess->animationManager, entry->animation);
    SpriteAnim_AttachInstance(entry->animation, &entry->spriteInstance);
    SpriteAnim_SetLayerPaletteOffset(entry->animation, 0, paletteOffset);
    MenuUnitSprite_UpdateWorldPositionFromTile((MenuUnitTilePositionEntryAccess *)entry);
    if (MenuUnitSprite_HasUnitFlagMask(entry->unit, 0x200)) {
        SpriteInstance_SetColor(&entry->spriteInstance, 0x318c);
    }
    if (entry->animationId == 0x19 || entry->animationId == 1) {
        entry->animation->flags |= SPRITE_ANIMATION_FLAG_LOOPING;
        entry->animation->flags &= ~SPRITE_ANIMATION_FLAG_PAUSED;
    }
}

void MenuUnitSprite_DisableAnimationTwentyFiveLooping(MenuUnitAnimationLoopEntryAccess *entry) {
    if (entry->animation == 0) return;
    if (entry->animationId != 0x19) return;
    entry->animation->flags &= ~SPRITE_ANIMATION_FLAG_LOOPING;
    entry->animationId = 0;
}

extern void SpriteAnim_DetachInstance(void *, void *);
extern void SpriteAnim_Release(void *, void *);


void MenuUnitSprite_ReleaseEntryAnimation(MenuUnitAnimationReleaseEntryAccess *entry) {
    MenuUnitAnimationReleaseRuntimeAccess *runtime = &gMenuUnitListRuntimeHeader.releasedAnimation;
    s32 entryMode;
    if (entry->animation != 0) {
        SpriteAnim_DetachInstance(entry->animation, &entry->spriteInstance);
        SpriteAnim_Release(runtime->animationManager, entry->animation);
        entry->animation = 0;
    }
    entryMode = PartyMenu_GetEntryMode();
    if (entryMode != 0 && (u8)(entryMode + 0xfc) > 1) return;
    if (MenuUnitSprite_HasUnitFlagMask(entry->unit, 0x200)) return;
    if (!MenuUnitSprite_HasUnitFlagMask(entry->unit, 0x2000)) return;
    entry->unit->flags &= ~0x2000;
}

void PartyMenu_SetEntrySpriteWhiteColor(MenuSpriteWhiteColorEntryAccess *entry) {
    if (entry->animation == 0) return;
    if (MenuUnitSprite_HasUnitFlagMask(entry->unit, 0x200)) return;
    SpriteInstance_SetColor(&entry->spriteInstance, 0x7fff);
}

BOOL PartyMenu_IsSpriteResourceQueueEmpty(void) {
    return MenuSprites_IsResourceLoadQueueEmpty();
}

#pragma push
extern s32 Map_GetTileHeight(u32, u32);
extern void SpriteInstance_SetWorldPosition(void *, s32, s32, s32);

#pragma opt_propagation off
void MenuUnitSprite_UpdateWorldPositionFromTile(MenuUnitTilePositionEntryAccess *entry) {
    u32 tileX = entry->tileX;
    u32 tileY = entry->tileY;
    s16 worldX = tileX * 32 + 16;
    s16 worldZ = tileY * 32 + 16;
    s16 worldHeight = (s16)(Map_GetTileHeight(tileX, tileY) << 4);
    SpriteInstance_SetWorldPosition(&entry->spriteInstance, worldX, worldHeight, worldZ);
}
#pragma pop

extern void SpriteInstance_SetAlpha(SpriteInstance *spriteInstance, u32 alpha);

void PartyMenu_SetEntrySpriteAlpha(struct PartyMenuUnitEntry *entry, u32 alpha) {
    SpriteInstance_SetAlpha(&((MenuUnitSpriteEntryAccess *)entry)->spriteInstance, alpha);
}

extern u32 UnitData_GetProperty(u32, u32, u32);

void MenuUnitSprite_CreateAnimationFromEntry(MenuSpriteEntryAccess *sourceEntry, u32 a) {
    MenuSpriteContextAccess *context = &gMenuUnitListRuntimeHeader.spriteAnimation;
    MenuSpriteEntryAccess *extraEntry = &context->entries[((s8 *)context)[0x145] + 1];
    u32 r;
    if (extraEntry->animation != 0) return;
    r = Unit_GetProperty(sourceEntry->unit, 4);
    r = UnitData_GetProperty(r & 0xff, a, 0x53);
    extraEntry->animation = SpriteAnim_Create(context->animationManager, r, sourceEntry->animationId, 1, 0);
    SpriteAnim_AddToActiveList(context->animationManager, extraEntry->animation);
    if ((extraEntry->animationId = sourceEntry->animationId) == 0x19 || extraEntry->animationId == 1) {
        extraEntry->animation->flags |= SPRITE_ANIMATION_FLAG_LOOPING;
        extraEntry->animation->flags &= ~SPRITE_ANIMATION_FLAG_PAUSED;
    }
}

void MenuUnitSprite_TransferStagedAnimation(MenuUnitStagingEntryAccess *entry) {
    MenuUnitTransferContextAccess *runtimeAccess = &gMenuUnitListRuntimeHeader.animationTransfer;
    MenuUnitStagingEntryAccess *stagingEntry = &runtimeAccess->entries[((s8 *)runtimeAccess)[0x145] + 1];
    void *animation = stagingEntry->animation;
    if (animation == 0) return;
    if (entry->animation != 0) return;
    entry->animation = animation;
    SpriteInstance_InitForProjection(&entry->projectionInstance);
    SpriteAnim_AttachInstance(entry->animation, &entry->projectionInstance);
    MenuUnitSprite_UpdateWorldPositionFromTile((MenuUnitTilePositionEntryAccess *)entry);
    runtimeAccess->tintCounter = 0x1f;
    stagingEntry->animation = 0;
}

extern s32 SpriteAnim_GetPaletteData(void *, void *, void *);
extern void Mem_Free(void *);
extern void *Mem_AllocFromHeap(s32, s32, s32, s32);
extern void MI_CpuCopy8(void *, void *, s32);
extern void SpriteAnim_SetPaletteOverrideBuffer(void *, void *, void *, s32);

s32 MenuSpritePalette_CopyBuffer(void) {
    MenuSpritePaletteCopyRuntimePrefixView *runtime = &gMenuUnitListRuntimeHeader.paletteCopy;
    MenuSpritePaletteCopyEntryView *stagingEntry = &runtime->entries[((s8 *)runtime)[0x145] + 1];
    s32 paletteByteCount;
    void *sourcePaletteData;
    s32 allocateFromFront, signedAllocationByteCount;
    if (stagingEntry->animation == 0) return 1;
    paletteByteCount = SpriteAnim_GetPaletteData(runtime->animationManager, stagingEntry->animation, &sourcePaletteData);
    if (paletteByteCount == 0) return 0;
    if (runtime->paletteOverrideBuffer != 0) {
        Mem_Free(runtime->paletteOverrideBuffer);
        runtime->paletteOverrideBuffer = 0;
    }
    signedAllocationByteCount = paletteByteCount; allocateFromFront = paletteByteCount < 0 ? 0 : (signedAllocationByteCount = paletteByteCount, 1);
    runtime->paletteOverrideBuffer = Mem_AllocFromHeap(3, signedAllocationByteCount >= 0 ? signedAllocationByteCount : -signedAllocationByteCount, 2, allocateFromFront);
    runtime->tintCounter = -2;
    MI_CpuCopy8(sourcePaletteData, runtime->paletteOverrideBuffer, paletteByteCount);
    SpriteAnim_SetPaletteOverrideBuffer(runtime->animationManager, stagingEntry->animation, runtime->paletteOverrideBuffer, 0);
    return 1;
}

extern void SpriteAnim_TintPaletteOverride(void *, void *, s32, s32);

s32 MenuSpritePalette_PollTint(MenuUnitTintEntryAccess *entry) {
    MenuUnitTintContextAccess *runtimeAccess = &gMenuUnitListRuntimeHeader.paletteTint;
    if (runtimeAccess->tintCounter < -1) return 0;
    if (entry->animation == 0) return 1;
    if (runtimeAccess->tintCounter < 0) {
        if (runtimeAccess->paletteBuffer != 0) {
            SpriteAnim_SetPaletteOverrideBuffer(runtimeAccess->animationManager, entry->animation, 0, 0);
            Mem_Free(runtimeAccess->paletteBuffer);
            runtimeAccess->paletteBuffer = 0;
        }
        runtimeAccess->tintCounter = -1;
        return 1;
    }
    SpriteAnim_TintPaletteOverride(runtimeAccess->animationManager, entry->animation, 0x7fff, (u8)runtimeAccess->tintCounter);
    runtimeAccess->tintCounter = runtimeAccess->tintCounter - 1;
    return 0;
}

extern void MI_CpuFill8(void *, s32, s32);
extern void Graphics_ConfigureDisplayLayout(s32);
extern void GraphicsHeap_Init(s32);
extern void Scene_InitializeUiResources(s32);
extern void Msg_LoadGroup(s32, s32, s32);
extern void Scene_BeginSharedResourceLoads(s32);
extern void SystemData_LoadTable(u32, s32);

void MenuUnitList_InitializeRuntime(void) {
    MI_CpuFill8(&gMenuUnitListRuntimeHeader, 0, sizeof(gMenuUnitListRuntimeHeader));
    gMenuUnitListRuntimeHeader.lifecycle.lifecycleState = 1;
    Graphics_ConfigureDisplayLayout(2);
    GraphicsHeap_Init(3);
    Scene_InitializeUiResources(3);
    Msg_LoadGroup(5, 0x34, 0);
    if (PartyMenu_GetEntryMode() == 5) {
        Msg_LoadGroup(5, 0x32, 0);
    }
    Scene_BeginSharedResourceLoads(3);
    if (PartyMenu_GetEntryMode() == 5) {
        SystemData_LoadTable(0xc, -1);
    }
}

extern void Efx_InitializeSceneRuntime(void);

void Efx_InitializeSceneRuntimeThunk(void) {
    Efx_InitializeSceneRuntime();
}

extern void *gUiWindowSharedStatusLayoutResource;
extern void *gUiWindowSharedHelpLayoutResource;
extern void UiWindow_ReleaseSharedWindows(s32);
extern void UiResource_FreeLoadedData(void *);
extern void Scene_ReleaseSharedWindowTextures(void);

void MenuUnitList_ReleaseSharedUiResources(void) {
    UiWindow_ReleaseSharedWindows(0);
    UiResource_FreeLoadedData(gUiWindowSharedStatusLayoutResource);
    gUiWindowSharedStatusLayoutResource = 0;
    UiResource_FreeLoadedData(gUiWindowSharedHelpLayoutResource);
    gUiWindowSharedHelpLayoutResource = 0;
    Scene_ReleaseSharedWindowTextures();
}

extern u16 *Scene_GetPreviousState(void);
extern void Scene_SetSharedUiMessageUnloadGate(s32);
extern void Scene_StopRuntimeTasks(void);
extern void Efx_ReleaseSceneRuntimeResources(void);
extern void Scene_ReleaseUiResources(void);
extern void Scene_ReleaseLoadedUiResources(void);
extern void SystemData_FreeTable(u32);
extern void MsgGroup_Unload(s32);
extern void UiTexture_ReleaseAll(void);
extern void UiResource_ReleaseAllLoadRequests(void);
extern void Scene_NoopUiCleanup(void);
extern void GraphicsHeap_Shutdown(void);

void MenuUnitList_ReleaseSceneResources(void) {
    u16 *previousSceneState = Scene_GetPreviousState();
    if (previousSceneState[0] == 2 && previousSceneState[1] == 0) {
        if (PartyMenu_GetEntryMode() == 4) {
            Scene_SetSharedUiMessageUnloadGate(0);
        }
    }
    Scene_StopRuntimeTasks();
    Efx_ReleaseSceneRuntimeResources();
    Scene_ReleaseUiResources();
    Scene_ReleaseLoadedUiResources();
    if (PartyMenu_GetEntryMode() == 5) {
        SystemData_FreeTable(0xc);
    }
    if (PartyMenu_GetEntryMode() == 5) {
        MsgGroup_Unload(0x32);
    }
    MsgGroup_Unload(0x34);
    UiTexture_ReleaseAll();
    UiResource_ReleaseAllLoadRequests();
    Scene_NoopUiCleanup();
    GraphicsHeap_Shutdown();
}

extern u8 gMenuConstructedUnit[];
extern MenuUnitTemplateBoundsAccess *ResourceLoad_GetEntryTemplateData(void);
extern s32 EventScript_GetMenuUnitTemplateIndex(void);
extern void Unit_BuildPlacementConfigFromEventTemplate(void *, void *);
extern u8 UnitRoster_CalculateBiasedGrowthAverage(s32);
extern void Unit_InitRecord(void *, void *);
extern void Unit_RerollDuplicateName(void *, s32);
extern void Unit_LearnTemplateAbilities(void *, void *);

void MenuUnitList_InitializeTemplateUnit(void) {
    MenuUnitCreationConfigAccess creationConfig;
    MenuUnitCreationConfigAccess *config;
    MenuUnitTemplateBoundsAccess *templateEntries = ResourceLoad_GetEntryTemplateData();
    MenuUnitTemplateBoundsAccess *templateEntry;
    u8 *constructedUnit = gMenuConstructedUnit;
    config = &creationConfig;
    MI_CpuFill8(config, 0, 0x1c);
    templateEntry = templateEntries + EventScript_GetMenuUnitTemplateIndex();
    Unit_BuildPlacementConfigFromEventTemplate(config, templateEntry);
    config->growthAdvanceLimit = UnitRoster_CalculateBiasedGrowthAverage(0);
    if (config->growthAdvanceLimit < templateEntry->lowerGrowthBound) config->growthAdvanceLimit = templateEntry->lowerGrowthBound;
    if (config->growthAdvanceLimit > templateEntry->upperGrowthBound) config->growthAdvanceLimit = templateEntry->upperGrowthBound;
    Unit_InitRecord(constructedUnit, config);
    Unit_RerollDuplicateName(constructedUnit, 0);
    Unit_LearnTemplateAbilities(constructedUnit, templateEntry);
}

#pragma push
extern s32 UnitList_CollectUnits(s32, s32, void *, s32);
extern void Array_SortRecordsWithWorkspace(s32 *, u8 *, s32, s32, PartyMenuUnitComparator);
extern void *MenuSprites_GetAnimationManager(void);
extern void ItemInfo_SetUnit(void *);
extern void ItemInfo_ShowEquipment(s32);

#pragma opt_lifetimes off
void MenuUnitList_BuildEntries(s32 requestedBatchSpan) {
    MenuUnitListBuildContextPrefixView *listContext = &gMenuUnitListRuntimeHeader.build;
    u32 collectedUnits[24];
    u32 sortedUnits[24];
    u8 sortWorkspace[0x64];
    s32 signedAllocationByteCount;
    s32 allocateFromFront;
    s32 entryStorageByteCount;
    MenuUnitListBuildEntryView *entry;
    s32 entryIndex;
    listContext->entryCount = UnitList_CollectUnits(6, 0, collectedUnits, 0x18);
    listContext->selectedEntryIndex = 0;
    MI_CpuFill8(sortedUnits, 0, 0x60);
    entryIndex = 0;
    goto c1;
b1:
    sortedUnits[entryIndex] = collectedUnits[entryIndex];
    entryIndex++;
c1:
    if (entryIndex < listContext->entryCount) goto b1;
    Array_SortRecordsWithWorkspace((s32 *)sortWorkspace, (u8 *)sortedUnits, 4, listContext->entryCount, UnitSort_GetComparator(1));
    entryStorageByteCount = (listContext->entryCount + 2) * 0x70;
    signedAllocationByteCount = entryStorageByteCount; allocateFromFront = entryStorageByteCount < 0 ? 0 : (signedAllocationByteCount = entryStorageByteCount, 1);
    listContext->entries = Mem_AllocFromHeap(7, signedAllocationByteCount >= 0 ? signedAllocationByteCount : -signedAllocationByteCount, 2, allocateFromFront);
    MI_CpuFill8(listContext->entries, 0, signedAllocationByteCount);
    listContext->animationManager = MenuSprites_GetAnimationManager();
    entryIndex = 0;
    listContext->paletteOverrideBuffer = 0;
    listContext->extraEntry = 0;
    entry = listContext->entries;
    goto c2;
b2:
    entry->unit = (MenuUnitEquipmentSourcePrefixView *)sortedUnits[entryIndex];
    entry->tileX = entryIndex % 6;
    entry->tileY = (entryIndex / 6) * 2 + 2;
    if (entry->unit != 0) {
        s32 equipmentSlotIndex = 0;
        goto c3;
b3:
        entry->equipmentItemIdsSnapshot[equipmentSlotIndex] = entry->unit->equipmentItemIds[equipmentSlotIndex];
        equipmentSlotIndex++;
c3:
        if (equipmentSlotIndex < 5) goto b3;
        entry->rAbilityIdSnapshot = Unit_GetProperty(entry->unit, 0x28);
        entry->pAbilityIdSnapshot = Unit_GetProperty(entry->unit, 0x29);
    }
    entryIndex++;
    entry++;
c2:
    if (entryIndex < listContext->entryCount) goto b2;
    if (PartyMenu_GetEntryMode() == 1) {
        MenuUnitListBuildEntryView *extraEntry = (MenuUnitListBuildEntryView *)((u8 *)listContext->entries + listContext->entryCount * 0x70);
        extraEntry->unit = (MenuUnitEquipmentSourcePrefixView *)listContext->constructedUnitStorage;
        extraEntry->tileX = 0;
        extraEntry->tileY = 0;
        listContext->extraEntry = extraEntry;
        listContext->selectedEntryIndex = listContext->entryCount;
        listContext->entryCount = listContext->entryCount + 1;
    }
    ItemInfo_SetUnit(*(void **)((u8 *)listContext->entries + listContext->selectedEntryIndex * 0x70));
    ItemInfo_ShowEquipment(-1);
    listContext->spriteCreationCursor = 0;
    if (requestedBatchSpan > listContext->entryCount) requestedBatchSpan = listContext->entryCount;
    listContext->spriteCreationBatchSpan = requestedBatchSpan;
}
#pragma pop

#pragma push
#pragma opt_strength_reduction off
s32 MenuUnitList_ProcessSpriteCreationBatch(void) {
    MenuUnitCreationBatchAccess *batchState = &gMenuUnitListRuntimeHeader.creationBatch;
    s32 attemptedCreation = 0;
    s32 entryIndex;
    if (batchState->creationCursor >= batchState->entryCount) return 0;
    entryIndex = batchState->creationCursor;
    goto cond;
body:
    if (entryIndex >= batchState->entryCount) goto done;
    MenuUnitSprite_CreateProjectedAnimation((MenuUnitSpriteEntryAccess *)&batchState->entries[entryIndex]);
    attemptedCreation = 1;
    entryIndex++;
cond:
    if (entryIndex < batchState->creationCursor + batchState->batchSpan) goto body;
done:
    batchState->creationCursor += batchState->batchSpan;
    return attemptedCreation;
}
#pragma pop

void MenuUnitList_ReleaseEntryStorage(void) {
    MenuUnitEntryStorageAccess *runtime = &gMenuUnitListRuntimeHeader.entryStorage;
    MenuUnitReleaseEntryStrideAccess *entry = runtime->entries;
    s32 entryIndex = 0;
    goto cond;
body:
    MenuUnitSprite_ReleaseEntryAnimation((MenuUnitAnimationReleaseEntryAccess *)entry);
    entryIndex++;
    entry++;
cond:
    if (entryIndex < runtime->entryCount) goto body;
    if (runtime->entries != 0) {
        Mem_Free(runtime->entries);
        runtime->entries = 0;
    }
    if (runtime->paletteOverrideBuffer != 0) {
        Mem_Free(runtime->paletteOverrideBuffer);
        runtime->paletteOverrideBuffer = 0;
    }
}

extern s32 Scene_GetMenuTaskHandle(void);
extern void *Task_Create(u32 heapId, u32 entryPoint, s32 stackByteCount, s16 taskId);
extern void Scene_SetMenuTaskHandle(s32 menuTaskHandle);
extern void PartyMenu_RunTask(void);

void PartyMenu_StartTaskIfAbsent(void) {
    u32 *taskWords;
    if (Scene_GetMenuTaskHandle() != 0) return;
    taskWords = Task_Create(0, (u32)PartyMenu_RunTask, 0, 0xb0);
    taskWords[2] = 0;
    Scene_SetMenuTaskHandle((s32)taskWords);
}

extern char gBtStatusDslResourceName[];
extern u8 gHelpDslResourceName[];

extern void Scene_StartRuntimeTasks(s32);
extern s32 Map_IsInitialized(void);
extern void MapCursor_SetMode(s32);
extern void MapCursor_SetSuspended(s32);
extern void MapCursor_SetWrapEnabled(s32);
extern void Map_SetDirectQuadSubmissionEnabled(s32);
extern void Map_RequestDefaultLoad(s32);
extern s32 Map_IsLoaded(void);
extern void Map_SetCellHighBitInverted(s32, s32, s32);
extern void Map_SetQuadGroupVisible(s32, s32);
extern void MapCursor_InitForCurrentMap(void);
extern s32 ResourceHeap_Alloc(s32, s32);
extern void Sound_RequestCommonBanks(s32);
extern void ItemIcon_StartPaletteLoad(s32);
extern void ItemIcon_StartBankRead(s32, s32);
extern void Scene_EnsureSharedWindowTextures(void);
extern void *UiLayout_Load(void *, s32);
extern void MenuSprites_StartContextCreationTask(s32);
extern s32 Scene_FinishSharedWindowTextureRebinding(void);
extern s32 ItemIcon_PollLoads(void);
extern s32 Sound_FinishCommonBankLoads(s32);
extern s32 ItemInfo_IsTaskActive(void);
extern void UiWindow_CreateSharedWindows(s32);
extern void ResourceLoad_BeginEntryDataPairLoads(s32, s32);
extern s32 ResourceLoad_PollEntryDataPairLoads(void);
extern void ResourceLoad_ReleaseEntryDataPair(void);
extern s32 MenuSprites_HasContext(void);
extern s32 PartyMenu_IsSceneMusicEnabled(void);
extern void *EventAudio_LoadMidi(s32);
extern s32 SndPlayer_FinishArchiveLoad(void *);
extern void SndPlayer_Start(void *, s32);
extern s32 PartyMenu_IsMenuTaskAbsent(void);
extern void ItemIcon_UnloadSlot(s32);
extern void ResourceHeap_Free(s32, s32);
extern void Map_RequestUnload(void);
extern s32 Map_IsUnloadedOrUninitialized(void);
extern void SndPlayer_FadeVolume(void *, s32, s32);
extern void SndPlayer_UnloadArchive(void *);
extern s32 FileEntry_AreAllDone(void);
extern void MenuSprites_StartContextDestructionTask(void);
extern void Scene_PauseBattleRuntimeTasks(void);
extern void MapCursor_DisableGlobal(void);
extern void Map_ReleaseContext(void);
extern void Sound_UnloadCommonBanks(s32);
extern s32 Map_IsContextMissing(void);
extern s32 MenuSprites_IsContextMissing(void);

s32 PartyMenu_StepSceneLifecycle(void) {
    PartyMenuSceneLifecycleAccess *runtime = &gMenuUnitListRuntimeHeader.sceneLifecycle;
    s32 nextLifecycleState, windowTexturesReady, itemIconLoadsReady;
    switch (gMenuUnitListRuntimeHeader.sceneLifecycle.lifecycleState) {
    case 1:
        Scene_StartRuntimeTasks(0);
        gMenuUnitListRuntimeHeader.sceneLifecycle.lifecycleState = 4;
        break;
    case 4:
        if (Map_IsInitialized() == 0) break;
        {
            s32 mapResourceId = 0x1772;
            MapCursor_SetMode(0);
            MapCursor_SetSuspended(1);
            MapCursor_SetWrapEnabled(1);
            if (PartyMenu_GetEntryMode() == 1) mapResourceId = 0x1772;
            Map_SetDirectQuadSubmissionEnabled(1);
            Map_RequestDefaultLoad(mapResourceId);
        }
        gMenuUnitListRuntimeHeader.sceneLifecycle.lifecycleState = 5;
        break;
    case 5:
        if (Map_IsLoaded() == 0) break;
        if (PartyMenu_GetEntryMode() == 0 || PartyMenu_GetEntryMode() == 4 || PartyMenu_GetEntryMode() == 5) {
            Map_SetCellHighBitInverted(0, 0, 0);
            Map_SetQuadGroupVisible(5, 0);
            Map_SetQuadGroupVisible(1, 0);
        }
        MapCursor_InitForCurrentMap();
        gMenuUnitListRuntimeHeader.sceneLifecycle.lifecycleState = 9;
        break;
    case 9:
        runtime->itemIconBankBufferAddress = ResourceHeap_Alloc(0, 0x18000);
        Sound_RequestCommonBanks(8);
        ItemIcon_StartPaletteLoad(7);
        ItemIcon_StartBankRead(0, runtime->itemIconBankBufferAddress);
        ItemIcon_StartBankRead(1, runtime->itemIconBankBufferAddress + 0x8000);
        if (PartyMenu_GetEntryMode() != 5) {
            ItemIcon_StartBankRead(2, runtime->itemIconBankBufferAddress + 0x10000);
        }
        Scene_EnsureSharedWindowTextures();
        gUiWindowSharedStatusLayoutResource = UiLayout_Load(gBtStatusDslResourceName, 2);
        gUiWindowSharedHelpLayoutResource = UiLayout_Load(gHelpDslResourceName, 2);
        MenuSprites_StartContextCreationTask(6);
        gMenuUnitListRuntimeHeader.sceneLifecycle.lifecycleState = 10;
        break;
    case 10:
        nextLifecycleState = 0xd;
        windowTexturesReady = Scene_FinishSharedWindowTextureRebinding();
        itemIconLoadsReady = ItemIcon_PollLoads();
        if (Sound_FinishCommonBankLoads(8) == 0 || windowTexturesReady == 0) break;
        if (ItemInfo_IsTaskActive() == 0 || itemIconLoadsReady == 0) break;
        UiWindow_CreateSharedWindows(0);
        if (PartyMenu_GetEntryMode() == 1) nextLifecycleState = 0xb;
        gMenuUnitListRuntimeHeader.sceneLifecycle.lifecycleState = nextLifecycleState;
        break;
    case 11:
        ResourceLoad_BeginEntryDataPairLoads(0, 7);
        gMenuUnitListRuntimeHeader.sceneLifecycle.lifecycleState = 0xc;
        break;
    case 12:
        if (ResourceLoad_PollEntryDataPairLoads() == 0) break;
        MenuUnitList_InitializeTemplateUnit();
        ResourceLoad_ReleaseEntryDataPair();
        gMenuUnitListRuntimeHeader.sceneLifecycle.lifecycleState = 0xd;
        break;
    case 13:
        if (MenuSprites_HasContext() == 0) break;
        MenuUnitList_BuildEntries(9);
        MenuUnitList_ProcessSpriteCreationBatch();
        gMenuUnitListRuntimeHeader.sceneLifecycle.lifecycleState = 0xe;
        break;
    case 14:
        if (MenuSprites_IsResourceLoadQueueEmpty() == 0) break;
        if (MenuUnitList_ProcessSpriteCreationBatch() != 0) {
            gMenuUnitListRuntimeHeader.sceneLifecycle.lifecycleState = 0xe;
        } else if (PartyMenu_IsSceneMusicEnabled() == 0) {
            gMenuUnitListRuntimeHeader.sceneLifecycle.lifecycleState = 0x11;
        } else {
            void *musicPlayer = EventAudio_LoadMidi(0x27);
            runtime->musicPlayer = musicPlayer;
            gMenuUnitListRuntimeHeader.sceneLifecycle.lifecycleState = 2;
            if (musicPlayer == 0) gMenuUnitListRuntimeHeader.sceneLifecycle.lifecycleState = 0x11;
        }
        break;
    case 2:
        if (SndPlayer_FinishArchiveLoad(runtime->musicPlayer) == 0) break;
        SndPlayer_Start(runtime->musicPlayer, 0);
        gMenuUnitListRuntimeHeader.sceneLifecycle.lifecycleState = 0x11;
        break;
    case 17:
        PartyMenu_StartTaskIfAbsent();
        gMenuUnitListRuntimeHeader.sceneLifecycle.lifecycleState = 0x12;
        break;
    case 18:
        if (PartyMenu_IsMenuTaskAbsent() == 0) break;
        gMenuUnitListRuntimeHeader.sceneLifecycle.lifecycleState = 0xf;
        break;
    case 15:
        MenuUnitList_ReleaseEntryStorage();
        ItemIcon_UnloadSlot(3);
        ItemIcon_UnloadSlot(0);
        ItemIcon_UnloadSlot(1);
        ItemIcon_UnloadSlot(2);
        if (runtime->itemIconBankBufferAddress != 0) {
            ResourceHeap_Free(0, runtime->itemIconBankBufferAddress);
            runtime->itemIconBankBufferAddress = 0;
        }
        MapCursor_SetMode(0);
        MapCursor_SetSuspended(1);
        MapCursor_SetWrapEnabled(0);
        gMenuUnitListRuntimeHeader.sceneLifecycle.lifecycleState = 6;
        break;
    case 6:
        Map_RequestUnload();
        gMenuUnitListRuntimeHeader.sceneLifecycle.lifecycleState = 7;
        break;
    case 7:
        if (Map_IsUnloadedOrUninitialized() == 0) break;
        if (runtime->musicPlayer != 0) {
            SndPlayer_FadeVolume(runtime->musicPlayer, 0x10, 0);
            gMenuUnitListRuntimeHeader.sceneLifecycle.lifecycleState = 3;
        } else {
            gMenuUnitListRuntimeHeader.sceneLifecycle.lifecycleState = 8;
        }
        break;
    case 3:
        if (runtime->musicPlayer != 0 && *(s32 *)((u8 *)runtime->musicPlayer + 0xb0) == 0) {
            SndPlayer_UnloadArchive(runtime->musicPlayer);
            runtime->musicPlayer = 0;
        }
        if (runtime->musicPlayer == 0) gMenuUnitListRuntimeHeader.sceneLifecycle.lifecycleState = 8;
        break;
    case 8:
        if (FileEntry_AreAllDone() == 0) break;
        MenuSprites_StartContextDestructionTask();
        Scene_PauseBattleRuntimeTasks();
        MapCursor_DisableGlobal();
        Map_ReleaseContext();
        Sound_UnloadCommonBanks(8);
        gMenuUnitListRuntimeHeader.sceneLifecycle.lifecycleState = 0x10;
        break;
    case 16:
        if (Sound_FinishCommonBankLoads(runtime->commonBankMask) == 0) break;
        MenuUnitList_ReleaseSharedUiResources();
        gMenuUnitListRuntimeHeader.sceneLifecycle.lifecycleState = 0x13;
        break;
    case 19:
        if (Map_IsContextMissing() == 0) break;
        if (MenuSprites_IsContextMissing() == 0) break;
        gMenuUnitListRuntimeHeader.sceneLifecycle.lifecycleState = 0x14;
        return 4;
    case 20:
        break;
    }
    return 6;
}

// linker-alias: gHelpDslResourceName gBtStatusDslResourceName 0xc .data
char gBtStatusDslResourceName[28] =
    "bt_status\0\0\0"
    "help";
