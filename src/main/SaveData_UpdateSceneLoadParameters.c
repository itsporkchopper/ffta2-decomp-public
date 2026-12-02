#include "save_data.h"
typedef struct {
    u8 pad0[3];
    u8 f3_0 : 7;
    u8 queuedActionMode : 1;
    u8 pad4[0x1e];
    u16 unk_22;
    u8 entryPaletteVariantSelector, entryMapEffectResourceId, entryMapEffectSequenceRequest, streamId, midiId, f29, f2a, resultMessageOffset, messageImageId, detailMessageOffset;
} MenuEntryDefinitionView;
extern SaveSecondaryBlock *SaveData_GetSecondaryBlockThunk(void);
extern SaveSceneLoadParameters *SaveData_GetSceneLoadParameters(void);
extern void SaveData_PackSceneEntryParameters(SaveSceneEntryParameters *, void *);
extern void MI_CpuFill8(void *, u32, u32);
void SaveData_UpdateSceneLoadParameters(MenuEntryDefinitionView *entryDefinition) {
    SaveSecondaryBlock *secondarySaveBlock = SaveData_GetSecondaryBlockThunk();
    SaveSceneLoadParameters *sceneLoadParameters;
    if (entryDefinition != 0) {
        sceneLoadParameters = SaveData_GetSceneLoadParameters();
        sceneLoadParameters->unitTemplateIndex = entryDefinition->resultMessageOffset;
        sceneLoadParameters->unitTypeIndex = entryDefinition->messageImageId;
        sceneLoadParameters->entryMapId = entryDefinition->unk_22;
        sceneLoadParameters->streamId = entryDefinition->streamId;
        sceneLoadParameters->midiId = entryDefinition->midiId;
        sceneLoadParameters->entryMapEffectResourceId = entryDefinition->entryMapEffectResourceId;
        sceneLoadParameters->entryMapEffectSequenceRequest = entryDefinition->entryMapEffectSequenceRequest;
        sceneLoadParameters->entryPaletteVariantSelector = entryDefinition->entryPaletteVariantSelector;
        sceneLoadParameters->sceneUnitCheckMode = entryDefinition->detailMessageOffset;
        sceneLoadParameters->queuedActionMode = entryDefinition->queuedActionMode;
        sceneLoadParameters->selectedMessageRecordIndex = 0;
        SaveData_PackSceneEntryParameters(&secondarySaveBlock->sceneEntryParameters, entryDefinition);
    } else {
        MI_CpuFill8(&secondarySaveBlock->sceneLoadParameters, 0, 0x14);
    }
}
