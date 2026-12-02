#include "event_script_opcode.h"
#include "save_data.h"
extern u8 *SaveData_GetSceneLoadParameters(void);
extern u8 SaveData_GetByteVariable(u32 variableIndex);
extern SaveSecondaryBlock *SaveData_GetSecondaryBlockThunk(void);
extern void Map_ResetSavedAnimationStates(void);
extern u8 *SaveData_GetMetadata(void);
extern void EventScript_SetSelectedMapId(u16 mapId);
extern void EventScript_SetSceneLoadParameters(u8 mapEffectResourceId, u8 mapEffectSequenceRequest, u8 paletteVariantSelector, u8 worldMapAreaId);
extern void EventScript_SetSceneTransitionState(s16 sceneTransitionState);
s32 EventScript_OpRequestSceneTransition(EventScriptContext *self, u8 *opcodeCommand)
{
    u32 commandView = (u32)opcodeCommand;
    SaveSceneLoadParameters *sceneLoadParameters;
    u16 mapId;
    u8 mapEffectResourceId;
    u8 paletteVariantSelector;
    u8 worldMapAreaId;
    u8 mapEffectSequenceRequest;
    sceneLoadParameters = (SaveSceneLoadParameters *)SaveData_GetSceneLoadParameters();
    mapId = (u16)(((u8 *)commandView)[2] | (((u8 *)commandView)[3] << 8));
    mapEffectSequenceRequest = ((u8 *)commandView)[5] & 0xf;
    mapEffectResourceId = ((u8 *)commandView)[4];
    paletteVariantSelector = (((u8 *)commandView)[5] >> 4) & 1;
    worldMapAreaId = SaveData_GetByteVariable(0x16);
    if (SaveData_GetSecondaryBlockThunk()->controlFlags.preserveSavedState == 0) Map_ResetSavedAnimationStates();
    if (mapId == 0xffff) {
        if (SaveData_GetSecondaryBlockThunk()->controlFlags.preserveSavedState != 0) {
            mapId = sceneLoadParameters->selectedMapId;
            mapEffectResourceId = sceneLoadParameters->mapEffectResourceId;
            paletteVariantSelector = sceneLoadParameters->paletteVariantSelector;
            mapEffectSequenceRequest = sceneLoadParameters->mapEffectSequenceRequest;
            worldMapAreaId = sceneLoadParameters->worldMapAreaId;
        } else {
            mapId = sceneLoadParameters->entryMapId;
            mapEffectResourceId = sceneLoadParameters->entryMapEffectResourceId;
            paletteVariantSelector = sceneLoadParameters->entryPaletteVariantSelector;
            mapEffectSequenceRequest = sceneLoadParameters->entryMapEffectSequenceRequest;
        }
        if (mapEffectResourceId == 0xff) {
            mapEffectResourceId = ((SaveMetadata *)SaveData_GetMetadata())->cachedAreaEfxChoice;
            mapEffectSequenceRequest = 0;
            switch (mapEffectResourceId) {
            case 1: mapEffectSequenceRequest = 1; break;
            case 2: mapEffectSequenceRequest = 1; break;
            case 3: mapEffectSequenceRequest = 2; break;
            case 4: mapEffectSequenceRequest = 1; break;
            }
        }
    }
    EventScript_SetSelectedMapId(mapId);
    EventScript_SetSceneLoadParameters(mapEffectResourceId, mapEffectSequenceRequest, paletteVariantSelector, worldMapAreaId);
    EventScript_SetSceneTransitionState(1);
    return 0x1a;
}
