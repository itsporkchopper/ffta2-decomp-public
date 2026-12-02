#ifndef EFX_POOL_SHARED_STATE_H
#define EFX_POOL_SHARED_STATE_H

#include "types.h"

typedef struct {
    u32 magicResourceHandle;
    u8 tileInitialByte;
    u8 reserved05[3];
    u32 sharedEfxHandle;
    u32 fadeOutRequested;
    u32 resourceCleanupRequested;
    u32 currentResourceHandle;
    u8 skipCompletionWait;
    u8 currentSequenceSelector;
    u8 reserved1a[2];
} EfxSharedAndCurrentResourceState;

typedef struct {
    u32 instanceHandle;
    u8 state;
    u8 sequenceResourceIndex;
    u8 trackingKey;
    u8 sequenceSelector;
} EfxTrackedSequenceEntry;

typedef struct {
    u8 creationMode;
    u8 primaryBattleSlot;
    u8 skipCompletionWait;
    u8 useTrackedSlot;
    u8 trackingKey;
    /* Mode 1 uses an attachment count and slots. Mode 2 uses X and payload[0] as Y. */
    u8 countOrTileX;
    u8 payload[12];
} EfxInstanceCreationRequest;
typedef char EfxInstanceCreationRequestSizeCheck[(sizeof(EfxInstanceCreationRequest) == 0x12) ? 1 : -1];

u32 Efx_CreateRequestedCurrentOrTrackedInstance(EfxInstanceCreationRequest *request);

typedef union {
    u32 alignment;
    u8 bytes[8 * 3];
} EfxAttachmentTileStorage;

typedef struct {
    u8 primaryBattleSlot;
    u8 reserved01[3];
    u32 initialDataAddress;
    u32 initialDataSize;
    u32 handle;
    u32 attachmentSignalCallbackAddress;
    u32 attachmentSignalArgument;
    u32 primarySignalCallbackAddress;
    u32 primarySignalArgument;
    u8 cameraFocusTileX;
    u8 cameraFocusTileY;
    u8 reserved22[2];
    u32 instanceCreationFlags;
    u32 attachmentSignalMask;
    u32 spriteAlphaMultiplierAddress;
} EfxPoolInstanceRequest;

typedef struct {
    u8 precedingState[0x7d];
    s8 sharedEfxAlphaFactor;
    u8 precedingKindPadding[2];
    u32 currentResourceKind;
} EfxResourceDataView;

extern EfxAttachmentTileStorage gEfxFirstAttachmentTileKey;
extern EfxTrackedSequenceEntry gEfxTrackedSequenceEntries[4];
typedef struct {
    EfxSharedAndCurrentResourceState resourceControl;
    EfxTrackedSequenceEntry trackedSequenceEntries[4];
    EfxAttachmentTileStorage attachmentTiles;
} EfxPoolSharedState;

extern EfxPoolSharedState gEfxPoolSharedMagicResourceHandle;

#endif
