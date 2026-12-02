#include "file_entry_slot.h"
#include "save_data.h"
#include "script_vm.h"
typedef struct {
    s32 eventArchive;
    s32 messageArchive;
    s32 battleProgramArchive;
    s32 midiArchive;
    s32 soundEffectArchive;
} EventArchiveIndices;

typedef struct {
    s32 sceneEntryBufferAddress;
    s32 ownedMessageBufferAddress;
    s32 programBufferAddress;
    s32 indexedProgramDataAddress;
    s32 scriptOffsetsAddress;
    s32 messageDataAddress;
    s32 secondaryResourceSectionAddress;
    s32 vmContextAddress;
    u16 sceneResourceEntryId;
    u16 reserved22;
} EventResourceState;

typedef struct {
    EventArchiveIndices archiveIndices;
    EventResourceState resources;
} EventResourceRuntimeStorage;

// linker-alias: gEventResources gEventArchiveIndices 0x14 .bss
EventResourceRuntimeStorage gEventArchiveIndices;
extern EventResourceState gEventResources;

extern s32 UiResource_LoadFileByMode(s32 pathAddress, s32 heapId, s32 mode);
extern s32 Language_GetResourceIndex(void);
extern int OS_SPrintf(char *buffer, const char *format, ...);
extern void Mem_Free(u32 address);
extern FileEntrySlot *FileEntry_OpenPacked(s32 archiveIndex, const void *path, s32 entryIndex, s32 flags);
extern u32 FileEntry_GetSize(FileEntrySlot *entry);
extern void FileEntry_ReadBlocking(FileEntrySlot *entry, u32 destinationAddress, u32 byteCount);
extern void FileEntry_Close(FileEntrySlot *entry);
extern void EventScript_ReleaseResourcesAndResetSelection(s32 clearSavedSelection);

extern char gEventAllRomIndexPath[], gEventMessageIndexInitPathFmt[], gBtScrAllRomIndexPath[], gEventMidiRomIndexPath[], gEventSeRomIndexPath[];
void EventScript_BeginArchiveIndexLoads(void)
{
    u8 pathBuffer[0x40];
    gEventArchiveIndices.archiveIndices.eventArchive = UiResource_LoadFileByMode((s32)gEventAllRomIndexPath, 9, 1);
    OS_SPrintf((char *)pathBuffer, (const char *)gEventMessageIndexInitPathFmt, Language_GetResourceIndex());
    gEventArchiveIndices.archiveIndices.messageArchive = UiResource_LoadFileByMode((s32)pathBuffer, 9, 1);
    gEventArchiveIndices.archiveIndices.battleProgramArchive = UiResource_LoadFileByMode((s32)gBtScrAllRomIndexPath, 9, 1);
    gEventArchiveIndices.archiveIndices.midiArchive = UiResource_LoadFileByMode((s32)gEventMidiRomIndexPath, 9, 1);
    gEventArchiveIndices.archiveIndices.soundEffectArchive = UiResource_LoadFileByMode((s32)gEventSeRomIndexPath, 9, 1);
}

void EventScript_FinishArchiveIndexLoads(void)
{
    { FileEntrySlot *fileEntry = (FileEntrySlot *) gEventArchiveIndices.archiveIndices.eventArchive; gEventArchiveIndices.archiveIndices.eventArchive = fileEntry->readDestinationAddress; FileEntry_Close(fileEntry); }
    { FileEntrySlot *fileEntry = (FileEntrySlot *) gEventArchiveIndices.archiveIndices.messageArchive; gEventArchiveIndices.archiveIndices.messageArchive = fileEntry->readDestinationAddress; FileEntry_Close(fileEntry); }
    { FileEntrySlot *fileEntry = (FileEntrySlot *) gEventArchiveIndices.archiveIndices.battleProgramArchive; gEventArchiveIndices.archiveIndices.battleProgramArchive = fileEntry->readDestinationAddress; FileEntry_Close(fileEntry); }
    { FileEntrySlot *fileEntry = (FileEntrySlot *) gEventArchiveIndices.archiveIndices.midiArchive; gEventArchiveIndices.archiveIndices.midiArchive = fileEntry->readDestinationAddress; FileEntry_Close(fileEntry); }
    { FileEntrySlot *fileEntry = (FileEntrySlot *) gEventArchiveIndices.archiveIndices.soundEffectArchive; gEventArchiveIndices.archiveIndices.soundEffectArchive = fileEntry->readDestinationAddress; FileEntry_Close(fileEntry); }
}

extern u8 gEventMessageIndexReloadPathFmt[];
void EventScript_ReloadMessageIndex(void)
{
    u8 pathBuffer[0x40];
    if (gEventArchiveIndices.archiveIndices.messageArchive != 0) {
        Mem_Free(gEventArchiveIndices.archiveIndices.messageArchive);
        gEventArchiveIndices.archiveIndices.messageArchive = 0;
    }
    OS_SPrintf((char *)pathBuffer, (const char *)gEventMessageIndexReloadPathFmt, Language_GetResourceIndex());
    gEventArchiveIndices.archiveIndices.messageArchive = UiResource_LoadFileByMode((s32)pathBuffer, 9, 0);
}

extern void MI_CpuFill8();
void EventScript_InitResourceState(void)
{
    MI_CpuFill8(&gEventResources, 0, 0x24);
    gEventResources.sceneEntryBufferAddress = -1;
    gEventResources.ownedMessageBufferAddress = -1;
    gEventResources.indexedProgramDataAddress = -1;
    gEventResources.scriptOffsetsAddress = -1;
    gEventResources.messageDataAddress = -1;
    gEventResources.secondaryResourceSectionAddress = -1;
    gEventResources.vmContextAddress = -1;
}

extern u8 gEventMessagePakPathFmt[];
extern s32 Mem_AllocFromHeap();
extern s32 EventScript_DispatchVmNative(ScriptVm *vm, s32 functionId);
#pragma opt_lifetimes off
void EventScript_PrepareLoadedResources(s32 entryIndex)
{
    u8 pathBuffer[0x20];
    s32 *sceneEntryBuffer;
    s32 n;
    FileEntrySlot *fileEntry;
    s32 p;
    s32 programAddress;
    s32 fromFront;
    s32 vmContextSize;
    sceneEntryBuffer = (s32 *)gEventResources.sceneEntryBufferAddress;
    if ((s32)sceneEntryBuffer == -1) return;
    gEventResources.messageDataAddress = (s32)sceneEntryBuffer + sceneEntryBuffer[0];
    gEventResources.secondaryResourceSectionAddress = (s32)sceneEntryBuffer + sceneEntryBuffer[1];
    n = gEventArchiveIndices.archiveIndices.messageArchive;
    gEventResources.indexedProgramDataAddress = (s32)sceneEntryBuffer + sceneEntryBuffer[2];
    gEventResources.scriptOffsetsAddress = (s32)sceneEntryBuffer + sceneEntryBuffer[3];
    OS_SPrintf((char *)pathBuffer, (const char *)gEventMessagePakPathFmt, Language_GetResourceIndex());
    fileEntry = FileEntry_OpenPacked(n, pathBuffer, entryIndex, 1);
    n = FileEntry_GetSize(fileEntry);
    if (n > 0) {
        p = Mem_AllocFromHeap(2, n >= 0 ? n : -n, 2, 0);
        FileEntry_ReadBlocking(fileEntry, p, n);
    }
    FileEntry_Close(fileEntry);
    if (n > 0) {
        gEventResources.ownedMessageBufferAddress = p;
        gEventResources.messageDataAddress = p;
    } else {
        gEventResources.ownedMessageBufferAddress = -1;
        gEventResources.messageDataAddress = -1;
    }
    if (gEventResources.secondaryResourceSectionAddress == gEventResources.indexedProgramDataAddress) gEventResources.secondaryResourceSectionAddress = -1;
    programAddress = gEventResources.programBufferAddress;
    if (programAddress == -1) return;
    n = ScriptVm_GetContextSizeForProgram(programAddress, 0x200);
    vmContextSize = n;
    fromFront = n < 0 ? 0 : (vmContextSize = n, 1);
    p = Mem_AllocFromHeap(2, vmContextSize >= 0 ? vmContextSize : -vmContextSize, 2, fromFront);
    MI_CpuFill8(p, 0, vmContextSize);
    ScriptVm_BindProgram(p, programAddress, 0x200, (ScriptVmNativeHandler)EventScript_DispatchVmNative);
    gEventResources.vmContextAddress = p;
}
#pragma opt_lifetimes reset

void EventScript_ReleaseResources(void)
{
    if (gEventResources.sceneEntryBufferAddress != -1) Mem_Free(gEventResources.sceneEntryBufferAddress);
    if (gEventResources.ownedMessageBufferAddress != -1) Mem_Free(gEventResources.ownedMessageBufferAddress);
    if (gEventResources.vmContextAddress != -1) ScriptVm_Destroy(gEventResources.vmContextAddress);
    if (gEventResources.programBufferAddress != -1) Mem_Free(gEventResources.programBufferAddress);
    gEventResources.sceneEntryBufferAddress = -1;
    gEventResources.ownedMessageBufferAddress = -1;
    gEventResources.programBufferAddress = -1;
    gEventResources.indexedProgramDataAddress = -1;
    gEventResources.scriptOffsetsAddress = -1;
    gEventResources.messageDataAddress = -1;
    gEventResources.secondaryResourceSectionAddress = -1;
    gEventResources.vmContextAddress = -1;
}

extern u8 gEventAllPakPath[], gBtScrAllPakPath[];
s32 EventScript_LoadResources(s32 sceneEntryIndex, s32 programEntryIndex)
{
    s32 fileSize;
    FileEntrySlot *fileEntry;
    s32 loadBufferAddress;
    EventScript_ReleaseResources();
    fileEntry = FileEntry_OpenPacked(gEventArchiveIndices.archiveIndices.eventArchive, gEventAllPakPath, sceneEntryIndex, 1);
    fileSize = FileEntry_GetSize(fileEntry);
    if (fileSize == 4) {
        FileEntry_Close(fileEntry);
        return 0;
    }
    loadBufferAddress = Mem_AllocFromHeap(2, fileSize >= 0 ? fileSize : -fileSize, 2, 0);
    FileEntry_ReadBlocking(fileEntry, loadBufferAddress, fileSize);
    FileEntry_Close(fileEntry);
    gEventResources.sceneEntryBufferAddress = loadBufferAddress;
    if (programEntryIndex != 0) {
        fileEntry = FileEntry_OpenPacked(gEventArchiveIndices.archiveIndices.battleProgramArchive, gBtScrAllPakPath, programEntryIndex, 1);
        fileSize = FileEntry_GetSize(fileEntry);
        if (fileSize <= 0) {
            FileEntry_Close(fileEntry);
            goto end;
        }
        loadBufferAddress = Mem_AllocFromHeap(2, fileSize >= 0 ? fileSize : -fileSize, 2, 0);
        FileEntry_ReadBlocking(fileEntry, loadBufferAddress, fileSize);
        FileEntry_Close(fileEntry);
        gEventResources.programBufferAddress = loadBufferAddress;
    }
end:
    EventScript_PrepareLoadedResources(sceneEntryIndex);
    return 1;
}

extern void Scene_SetSubmode();
extern void EventScript_SetSavedResourceSelection();
extern void SaveData_UpdateSceneLoadParameters();
void EventScript_ResetAndSelectSceneResources(u16 sceneResourceEntryId, s32 resourceSelectionPairs, s32 menuEntryDefinition)
{
    Scene_SetSubmode(0);
    EventScript_ReleaseResourcesAndResetSelection(1);
    gEventResources.sceneResourceEntryId = sceneResourceEntryId;
    EventScript_SetSavedResourceSelection(resourceSelectionPairs);
    SaveData_UpdateSceneLoadParameters(menuEntryDefinition);
}
#define SAVED_RESOURCE_SELECTION_FIELD(selection, field) (*(u16 *)((u8 *)(selection) + ((u32)&((SaveEventState *)0)->field - (u32)&((SaveEventState *)0)->entryDataSelection)))
extern u16 EventScript_GetSavedEventFileIndexThunk(void);
extern u16 *EventScript_GetSavedResourceSelection();
s32 EventScript_LoadResourcesFromSavedSelection(s32 selectionMode)
{
    u32 sceneEntryIndex;
    u32 programEntryIndex;
    u16 *savedSelection;
    u32 sceneResourceEntryId;
    sceneEntryIndex = EventScript_GetSavedEventFileIndexThunk();
    sceneResourceEntryId = gEventResources.sceneResourceEntryId;
    programEntryIndex = 0;
    if (sceneResourceEntryId == 0 || sceneResourceEntryId == 0xffff) goto skip;
    savedSelection = EventScript_GetSavedResourceSelection();
    switch (selectionMode) {
    case 0:
        if (SAVED_RESOURCE_SELECTION_FIELD(savedSelection, modeZeroSceneEntryIndex) != 0) sceneEntryIndex = SAVED_RESOURCE_SELECTION_FIELD(savedSelection, modeZeroSceneEntryIndex);
        if (SAVED_RESOURCE_SELECTION_FIELD(savedSelection, programEntryIndex) != 0) programEntryIndex = SAVED_RESOURCE_SELECTION_FIELD(savedSelection, programEntryIndex);
        break;
    case 1:
        if (SAVED_RESOURCE_SELECTION_FIELD(savedSelection, modeOneSceneEntryIndex) != 0) sceneEntryIndex = SAVED_RESOURCE_SELECTION_FIELD(savedSelection, modeOneSceneEntryIndex);
        if (SAVED_RESOURCE_SELECTION_FIELD(savedSelection, programEntryIndex) != 0) programEntryIndex = SAVED_RESOURCE_SELECTION_FIELD(savedSelection, programEntryIndex);
        break;
    }
skip:
    if (sceneEntryIndex >= 0x45b) return 0;
    switch (selectionMode) {
    case 0:
    case 1:
        return EventScript_LoadResources(sceneEntryIndex, programEntryIndex);
    default:
        return 0;
    }
}

void EventScript_ReleaseResourcesAndResetSelection(s32 clearSavedSelection)
{
    EventScript_ReleaseResources();
    gEventResources.sceneResourceEntryId = 0;
    if (clearSavedSelection == 0) return;
    SaveData_UpdateSceneLoadParameters(0);
    EventScript_SetSavedResourceSelection(0);
}

u16 EventScript_GetSceneResourceEntryId(void)
{
    u16 sceneResourceEntryId = gEventResources.sceneResourceEntryId;
    if (sceneResourceEntryId == 0 || sceneResourceEntryId == 0xffff) sceneResourceEntryId = 0;
    return sceneResourceEntryId;
}

void EventScript_SetSceneResourceEntryId(u16 sceneResourceEntryId)
{
    gEventResources.sceneResourceEntryId = sceneResourceEntryId;
}

s32 EventScript_GetScriptOffsets(void)
{
    return gEventResources.scriptOffsetsAddress;
}

s32 EventScript_GetIndexedProgramData(void)
{
    return gEventResources.indexedProgramDataAddress;
}

s32 EventScript_GetMessageData(void)
{
    return gEventResources.messageDataAddress;
}

s32 EventScript_GetSecondaryResourceSection(void)
{
    return gEventResources.secondaryResourceSectionAddress;
}

s32 EventScript_GetVm(void)
{
    return gEventResources.vmContextAddress;
}

u16 EventScript_GetSavedEntryDataSelection(void)
{
    return SAVED_RESOURCE_SELECTION_FIELD(EventScript_GetSavedResourceSelection(), entryDataSelection);
}

s32 EventAudio_GetMidiArchiveIndex(void)
{
    return gEventArchiveIndices.archiveIndices.midiArchive;
}

s32 EventAudio_GetSoundEffectArchiveIndex(void)
{
    return gEventArchiveIndices.archiveIndices.soundEffectArchive;
}

// linker-alias: gEventMessageIndexInitPathFmt gEventAllRomIndexPath 0x1c .data
// linker-alias: gBtScrAllRomIndexPath gEventAllRomIndexPath 0x38 .data
// linker-alias: gEventMidiRomIndexPath gEventAllRomIndexPath 0x54 .data
// linker-alias: gEventSeRomIndexPath gEventAllRomIndexPath 0x74 .data
// linker-alias: gEventMessageIndexReloadPathFmt gEventAllRomIndexPath 0x94 .data
// linker-alias: gEventMessagePakPathFmt gEventAllRomIndexPath 0xb0 .data
// linker-alias: gEventAllPakPath gEventAllRomIndexPath 0xc8 .data
// linker-alias: gBtScrAllPakPath gEventAllRomIndexPath 0xe0 .data

char gEventAllRomIndexPath[248] =
    "event/rom/ev_all_rom.idx" "\0\0\0\0"
    "event/rom/ev_msg%d_rom.idx" "\0\0"
    "event/rom/btscr_all_rom.idx" "\0"
    "sound/event/event_midi_rom.idx" "\0\0"
    "sound/event/event_se_rom.idx" "\0\0\0\0"
    "event/rom/ev_msg%d_rom.idx" "\0\0"
    "event/rom/ev_msg%d.pak" "\0\0"
    "event/rom/ev_all.pak" "\0\0\0\0"
    "event/rom/btscr_all.pak";
