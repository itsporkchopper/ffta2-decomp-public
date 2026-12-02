#include "types.h"
extern void *UiObj_Create(s32 existingObjectAddress, s32 objectSizeBytes, void *messageHandler, void *initializationMessage);
extern void UiWindow_HandleSegmentedTextSequenceHost(void);
void *UiWindow_CreateSegmentedTextSequenceHost(u8 textSequenceKind, u32 entryParametersAddress, u32 unitAddress)
{
    struct { u8 textSequenceKind; u32 unitAddress; u32 entryParametersAddress; u32 t; void *initializationParameters; u32 id; } initializationStorage;
    initializationStorage.unitAddress = unitAddress;
    initializationStorage.textSequenceKind = textSequenceKind;
    initializationStorage.entryParametersAddress = entryParametersAddress;
    initializationStorage.initializationParameters = &initializationStorage;
    return UiObj_Create(0, 0x128, UiWindow_HandleSegmentedTextSequenceHost, &initializationStorage.t);
}
