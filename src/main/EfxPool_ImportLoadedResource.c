#pragma opt_strength_reduction off
#include "types.h"

typedef struct {
    u8 path[0x100];
} EfxArchivePathBuffer;

typedef struct {
    u8 typeIndex;
    u8 pad1[3];
    u16 resourceId;
    u8 pad2[0x24c - 6];
} EfxResourceGroupPrototype;

typedef struct EfxTimedEventRecordView {
    u8 eventOpcode;
    u8 pad1[0x11];
    u8 name[0x18];
    u8 b2a;
    u8 pad2b;
    u32 w2c;
    u8 pad30[4];
} EfxTimedEventRecordView;

typedef struct EfxTimedEventCommandView {
    u8 b0;
    u8 commandEntryKind;
    u8 pad2[0xe];
    u8 timedEventCount;
    u8 pad11[3];
    EfxTimedEventRecordView timedEvents[1];
} EfxTimedEventCommandView;

typedef struct EfxCommandResourceEntryTableView {
    u8 pad[3];
    u8 commandEntryCount;
    u8 pad4[0x10];
    EfxTimedEventCommandView *commandEntries[1];
} EfxCommandResourceEntryTableView;

typedef struct EfxSequenceCommandTableView {
    u8 pad[4];
    u8 pad4[0x28];
    EfxCommandResourceEntryTableView *commandResources[1];
} EfxSequenceCommandTableView;

typedef struct EfxPoolEntryAccess {
    u32 handle;
    u32 resourceGroup;
    u32 instanceAddress;
    u32 loadRequestIndex;
    u32 resourceByteCount;
    u16 resourceId;
    u8 state : 4;
    u8 b16h : 4;
    u8 b17;
    u32 nextEntryAddress;
    u32 previousEntryAddress;
    u8 sequenceResourceIndex;
    u8 pad21[3];
    u32 resourceKind;
} EfxPoolEntryAccess;

typedef struct { u32 resourceCount; u32 *resources[128]; } EfxSequenceResourceTableAccess;
extern EfxSequenceResourceTableAccess *gEfxCurrentSequenceResourceTable;
extern u8 gEfxAudioArchivePathTemplateStorage[];
extern u8 gEfxAudioCommonArchiveSkipTag[];
extern u8 gEfxAudioEventArchiveSkipTag[];
extern u8 gEfxAudioSumnArchiveSkipTag[];
extern void MI_CpuFill8(void *, u32, u32);
extern void Mem_SetAllocMode(u32);
extern void Mem_ResetAllocMode(void);
extern s32 Efx_ParseResource(u32, u32);
extern u32 Efx_CreateResourceGroup(void *);
extern u32 Efx_GetLoadBuffer(u32);
extern void Efx_ResetLoadRequest(u32);
extern s32 strstr(u8 *, u8 *);
extern void strcat(u8 *, u8 *);
extern void EfxAudio_RetainArchive(u32 *, u8 *, u32);

void EfxPool_ImportLoadedResource(EfxPoolEntryAccess *entry)
{
    u32 commandResourceIndex;
    u32 commandEntryIndex;
    u32 *sequenceResource;
    u32 *commandResource;
    u32 timedEventIndex;
    EfxResourceGroupPrototype prototype;
    EfxArchivePathBuffer archivePath;
    u8 *commandEntry;
    u8 *timedEvent;

    if (entry->resourceKind == 5) {
        Mem_SetAllocMode(5);
    }
    MI_CpuFill8(&prototype, 0, 0x24c);
    prototype.typeIndex = 1;
    prototype.resourceId = entry->resourceId;
    entry->resourceGroup = Efx_CreateResourceGroup(&prototype);
    if (Efx_ParseResource(Efx_GetLoadBuffer(entry->loadRequestIndex), entry->resourceByteCount) == 0) {
        Efx_ResetLoadRequest(entry->loadRequestIndex);
        if (entry->resourceKind == 5) {
            Mem_ResetAllocMode();
        }
        entry->state = 4;
        return;
    }
    Efx_ResetLoadRequest(entry->loadRequestIndex);
    commandResourceIndex = 0;
    entry->state = 8;
    sequenceResource = gEfxCurrentSequenceResourceTable->resources[entry->sequenceResourceIndex];
    goto ci;
bi:
    commandResource = (u32 *)sequenceResource[commandResourceIndex + 0xb];
    if (commandResource != 0) {
        commandEntryIndex = 0;
        goto cj;
bj:
        commandEntry = (u8 *)commandResource[commandEntryIndex + 5];
        if (commandEntry != 0 && commandEntry[1] == 2) {
            timedEventIndex = 0;
            goto ck;
bk:
            timedEvent = commandEntry + 0x14 + timedEventIndex * 0x34;
            if (timedEvent[0] == 5 && *(u32 *)(timedEvent + 0x2c) == 0 && timedEvent[0x2a] != 0) {
                archivePath = *(EfxArchivePathBuffer *)gEfxAudioArchivePathTemplateStorage;
                if (strstr(timedEvent + 0x12, gEfxAudioCommonArchiveSkipTag) == 0
                    && strstr(timedEvent + 0x12, gEfxAudioEventArchiveSkipTag) == 0
                    && strstr(timedEvent + 0x12, gEfxAudioSumnArchiveSkipTag) == 0) {
                    strcat(archivePath.path, timedEvent + 0x12);
                    EfxAudio_RetainArchive((u32 *)(timedEvent + 0x2c), archivePath.path, 0);
                }
            }
            timedEventIndex++;
ck:
            if (timedEventIndex < commandEntry[0x10]) goto bk;
        }
        commandEntryIndex++;
cj:
        if (commandEntryIndex < ((u8 *)commandResource)[3]) goto bj;
    }
    commandResourceIndex++;
ci:
    if (commandResourceIndex < 0x10) goto bi;
    if (entry->resourceKind == 5) {
        Mem_ResetAllocMode();
    }
}
