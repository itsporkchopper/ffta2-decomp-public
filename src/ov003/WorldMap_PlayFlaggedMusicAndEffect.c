#include "world_map_state.h"

typedef struct WorldMapEffectTransformAccess {
    u16 h0; u16 transformMode; u32 positionX; u32 positionY; u32 wc; u32 efxInstanceHandle; u8 pad[0x44 - 0x14];
    u32 scale; u32 depth; u32 spriteAlphaMultiplier;
} WorldMapEffectTransformAccess;
extern WorldMapState *gWorldMap;
extern s32 SaveData_GetFlag(u32 flagIndex);
extern void SaveData_SetFlag(u32 flagIndex, u32 flagValue);
extern void WorldMap_FadeOutAndUnloadMusic(u32 *task, u32 duration);
extern void *EventAudio_LoadMidi(u32 midiEntryId);
extern s32 SndPlayer_FinishArchiveLoad(void *player);
extern void SndPlayer_Start(void *player, u32 sequenceId);
extern WorldMapEffectTransformAccess *WorldMap_AllocateEffectSlot(void);
extern u32 EfxCommon_CreateInstanceHandleThunk(u32 sequenceResourceIndex, void *drawTransformMatrixAddress, void *spriteAlphaMultiplierAddress);
extern void EfxCommon_StartCachedInstanceSequenceFromByteId(u32 instanceHandle, u32 sequenceId);
extern s32 Efx_GetHandleStatus(u32 handle);
extern void WorldMap_ReleaseEffectSlot(WorldMapEffectTransformAccess *slot);

u32 WorldMap_PlayFlaggedMusicAndEffect(u32 *taskContext)
{
    WorldMapEffectTransformAccess *effectSlot;
    if (SaveData_GetFlag(0x2c) != 0) {
    WorldMap_FadeOutAndUnloadMusic(taskContext, 0x1e);
    gWorldMap->backgroundSoundPlayer = EventAudio_LoadMidi(0x30);
    for (;;) {
        if (SndPlayer_FinishArchiveLoad(gWorldMap->backgroundSoundPlayer) != 0) break;
        ((void (*)(u32))taskContext[3])(1);
    }
    SndPlayer_Start(gWorldMap->backgroundSoundPlayer, 0);
    SaveData_SetFlag(0x2c, 0);
    effectSlot = WorldMap_AllocateEffectSlot();
    effectSlot->scale = 0x1000;
    effectSlot->transformMode = 1;
    effectSlot->spriteAlphaMultiplier = 0x1f;
    effectSlot->positionX = gWorldMap->areaEffectSlots[0]->positionX;
    effectSlot->positionY = gWorldMap->areaEffectSlots[0]->positionY;
    effectSlot->depth = 0x15fd8;
    effectSlot->efxInstanceHandle = EfxCommon_CreateInstanceHandleThunk(0xf, &effectSlot->pad[0], &effectSlot->spriteAlphaMultiplier);
    EfxCommon_StartCachedInstanceSequenceFromByteId(effectSlot->efxInstanceHandle, 1);
    goto cond;
body:
    ((void (*)(u32))taskContext[3])(1);
cond:
    if (Efx_GetHandleStatus(effectSlot->efxInstanceHandle) != 5) goto body;
    WorldMap_ReleaseEffectSlot(effectSlot);
    return 1;
    } else {
        return 0;
    }
}
