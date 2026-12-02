#include "save_data.h"
#include "file_entry_slot.h"

typedef struct {
    u32 heapId;
    u16 baseMessageId;
    u16 reserved;
    u32 primaryFileHandle;
    u32 primaryByteCount;
    u32 primaryDataAddress;
    u32 secondaryFileHandle;
    u32 secondaryByteCount;
    u32 secondaryDataAddress;
} MsgGroupStorage;

typedef struct {
    u16 baseMessageId;
    u8 remainingRecordBytes[30];
} MsgGroupBaseMessageId;

typedef struct {
    u8 maxLineWidth;
    u8 segmentCount;
    u16 byteCount;
    u8 *encodedText;
    u32 reserved;
    u8 ownsEncodedText : 1;
} EventMessageTextRecord;

typedef struct {
    u8 pad0[4];
    u8 *glyphWidthTable;
    u8 pad8[0x14];
    u8 *glyphTable;
    u8 pad20[8];
    u32 localizedArchiveIndexAddress;
} MsgTextFontStateView;

typedef struct { s32 formatType; s32 f4; u8 *operand; u8 pad[12]; } TextFormattedValueRequest;

// linker-alias: gMsgGroupBaseMessageIds gMsgGroups 4 .bss
MsgGroupStorage gMsgGroups[0x2f];
extern MsgGroupBaseMessageId gMsgGroupBaseMessageIds[];
extern const u16 gMsgGroupInitialBaseMessageIds[];
extern MsgTextFontStateView gTextFontPaletteBlockCount;
extern u8 gMsgRomIndexPathFmt[];
extern u8 gMsgGroupPakPathFmt[];
extern u8 gMsgPakPathFmt[];

extern int OS_SPrintf(char *buffer, const char *format, ...);
extern s32 Language_GetResourceIndex(void);
extern void *FileEntry_Open(u32 pathAddress);
extern FileEntrySlot *FileEntry_OpenPacked(u8 *packedIndex, u32 pathAddress, s32 entryIndex, u32 queuePartition);
extern u32 FileEntry_GetSize(FileEntrySlot *entry);
extern u32 FileEntry_IsDone(FileEntrySlot *entry);
extern void FileEntry_Close(FileEntrySlot *entry);
extern void FileEntry_ReadBlocking(FileEntrySlot *entry, u32 destinationAddress, u32 byteCount);
extern void FileEntry_StartRead(FileEntrySlot *entry, u32 destinationAddress, u32 byteCount);
extern u32 Mem_AllocFromHeap(u32 heapId, s32 sizeBytes, u32 alignment, s32 fromFront);
extern void Mem_FreeThunk(u32 address);
extern void *Mem_AllocSigned();
extern void MI_CpuFill8(void *destination, u32 fillByte, u32 byteCount);
extern void MI_CpuCopy8(void *source, void *destination, u32 byteCount);
extern void MenuGraphics_LoadUnitArchiveIndex(void);
extern BOOL Text_IsControlCode(u32 encodedByte);
extern s32 Text_GetControlArgument(u8 *);
extern s32 Text_GetControlCode(s32);
extern s32 Text_ControlCodeEquals(s32, s32);
extern u8 Text_GetInlineGraphicWidth(s32);
extern s32 Text_GetLineLength(u8 *encodedText);
extern u8 *Text_ResolveSubstitution(u32 substitutionId, s32 argument);
extern void *Text_GetNextSegment(void *);
extern void Text_FormatEncodedValue(void *, void *);
extern void Text_Copy(u8 *, u8 *);
extern u32 FX_ModS32(u32 dividend, u32 divisor);
extern SaveMetadata *SaveData_GetMetadata(void);

s32 MsgGroup_LoadBlocking(u32 heapId, s32 groupNumber);
void MsgGroup_FreeEntry(s32 groupIndex);
void MsgGroup_Unload(s32 groupNumber);
s32 MsgGroup_GetLoadState(s32 groupNumber);
s32 EventMessage_GetTokenAdvance();
u8 Text_GetLineWidth(u8 *encodedText, s32 unused);
s32 Msg_GetEncodedByteLength(s32 messageId);

s32 MsgGroup_GetNumber(s32 groupIndex)
{
    return gMsgGroupBaseMessageIds[groupIndex].baseMessageId / 1000;
}

s32 MsgGroup_FindIndex(u32 messageId)
{
    s32 groupIndex = 0;
    goto cond;
body:
    {
        s32 baseMessageId = gMsgGroupBaseMessageIds[groupIndex].baseMessageId;
        if (messageId >= baseMessageId && (s32)messageId < baseMessageId + 1000) return groupIndex;
    }
    groupIndex++;
cond:
    if ((u32)groupIndex < 0x2f) goto body;
    return 0;
}

s32 Msg_GetGroupNumber(u32 messageId)
{
    return MsgGroup_GetNumber(MsgGroup_FindIndex(messageId));
}

void Msg_LoadLocalizedArchiveIndex(void)
{
    char pathBuffer[0x40];
    FileEntrySlot *fileEntry;
    u32 fileEntrySize, archiveIndexAddress;
    if (gTextFontPaletteBlockCount.localizedArchiveIndexAddress != 0) {
        Mem_FreeThunk(gTextFontPaletteBlockCount.localizedArchiveIndexAddress);
        gTextFontPaletteBlockCount.localizedArchiveIndexAddress = 0;
    }
    OS_SPrintf(pathBuffer, (const char *)gMsgRomIndexPathFmt, Language_GetResourceIndex());
    fileEntry = FileEntry_Open((u32)pathBuffer);
    fileEntrySize = FileEntry_GetSize(fileEntry);
    archiveIndexAddress = Mem_AllocFromHeap(0, fileEntrySize, 6, 0);
    gTextFontPaletteBlockCount.localizedArchiveIndexAddress = archiveIndexAddress;
    FileEntry_ReadBlocking(fileEntry, archiveIndexAddress, fileEntrySize);
    FileEntry_Close(fileEntry);
}

void Msg_InitializeGroupsAndArchiveIndices(void)
{
    s32 i;
    Msg_LoadLocalizedArchiveIndex();
    MI_CpuFill8(gMsgGroups, 0, sizeof(gMsgGroups));
    i = 0;
    goto cond;
body:
    gMsgGroupBaseMessageIds[i].baseMessageId = gMsgGroupInitialBaseMessageIds[i];
    i++;
cond:
    if (i < 0x2f) goto body;
    MsgGroup_Unload(0);
    MsgGroup_LoadBlocking(8, 0);
    MsgGroup_Unload(1);
    MsgGroup_LoadBlocking(8, 1);
    MsgGroup_Unload(9);
    MsgGroup_LoadBlocking(8, 9);
    MenuGraphics_LoadUnitArchiveIndex();
}

void Msg_ReloadBaseGroups(void)
{
    Msg_LoadLocalizedArchiveIndex();
    MsgGroup_Unload(0);
    MsgGroup_Unload(1);
    MsgGroup_Unload(9);
    MsgGroup_LoadBlocking(8, 0);
    MsgGroup_LoadBlocking(8, 1);
    MsgGroup_LoadBlocking(8, 9);
}

#pragma opt_strength_reduction off
s32 MsgGroup_PollAllPendingLoads(void)
{
    s32 allLoadsDone = 1;
    s32 groupIndex = 0;
    goto cond;
body:
    {
        MsgGroupStorage *group = &gMsgGroups[groupIndex];
        if (group->primaryFileHandle != 0) {
            if (FileEntry_IsDone((FileEntrySlot *)group->primaryFileHandle) != 0) {
                FileEntry_Close((FileEntrySlot *)group->primaryFileHandle);
                group->primaryFileHandle = 0;
            } else {
                allLoadsDone = 0;
            }
        }
        if (group->secondaryFileHandle != 0) {
            if (FileEntry_IsDone((FileEntrySlot *)group->secondaryFileHandle) != 0) {
                FileEntry_Close((FileEntrySlot *)group->secondaryFileHandle);
                group->secondaryFileHandle = 0;
            } else {
                allLoadsDone = 0;
            }
        }
    }
    groupIndex++;
cond:
    if (groupIndex < 0x2f) goto body;
    return allLoadsDone;
}
#pragma opt_strength_reduction reset

s32 MsgGroup_GetLoadState(s32 groupNumber)
{
    MsgGroupStorage *group = &gMsgGroups[MsgGroup_FindIndex((u16)(groupNumber * 1000))];
    if (group->primaryFileHandle != 0 || group->secondaryFileHandle != 0) return 1;
    if (group->primaryFileHandle == 0 && group->primaryDataAddress == 0 && group->secondaryFileHandle == 0 && group->secondaryDataAddress == 0) return 0;
    return 2;
}

#pragma opt_propagation off
s32 Msg_LoadGroup(u32 heapId, s32 groupNumber, u32 fromFront)
{
    char pathBuffer[0x20];
    s32 groupIndex;
    MsgGroupStorage *group;
    groupIndex = MsgGroup_FindIndex((u16)(groupNumber * 1000));
    if (MsgGroup_GetLoadState(groupNumber) != 0) return 0;
    group = &gMsgGroups[groupIndex];
    OS_SPrintf(pathBuffer, (const char *)gMsgPakPathFmt, Language_GetResourceIndex());
    group->primaryFileHandle = (u32)FileEntry_OpenPacked((u8 *)gTextFontPaletteBlockCount.localizedArchiveIndexAddress, (u32)pathBuffer, groupNumber, 1);
    group->primaryByteCount = FileEntry_GetSize((FileEntrySlot *)group->primaryFileHandle);
    group->primaryDataAddress = Mem_AllocFromHeap(heapId, group->primaryByteCount, 1, fromFront);
    group->heapId = heapId;
    FileEntry_StartRead((FileEntrySlot *)group->primaryFileHandle, group->primaryDataAddress, group->primaryByteCount);
    return 1;
}
#pragma opt_propagation reset

#pragma opt_propagation off
s32 MsgGroup_LoadBlocking(u32 heapId, s32 groupNumber)
{
    char pathBuffer[0x20];
    MsgGroupStorage *e;
    e = (MsgGroupStorage *)(u32)(MsgGroup_FindIndex((u16)(groupNumber * 1000)));
    if (MsgGroup_GetLoadState(groupNumber) != 0) return 0;
    e = &gMsgGroups[(s32)e];
    OS_SPrintf(pathBuffer, (const char *)gMsgGroupPakPathFmt, Language_GetResourceIndex());
    e->primaryFileHandle = (u32)FileEntry_OpenPacked((u8 *)gTextFontPaletteBlockCount.localizedArchiveIndexAddress, (u32)pathBuffer, groupNumber, 1);
    e->primaryByteCount = FileEntry_GetSize((FileEntrySlot *)e->primaryFileHandle);
    { s32 allocationSize = e->primaryByteCount; s32 fromFront; fromFront = allocationSize < 0 ? 0 : (allocationSize = allocationSize, 1); if (allocationSize < 0) allocationSize = -allocationSize; e->primaryDataAddress = Mem_AllocFromHeap(heapId, allocationSize, 1, fromFront); }
    e->heapId = heapId;
    FileEntry_ReadBlocking((FileEntrySlot *)e->primaryFileHandle, e->primaryDataAddress, e->primaryByteCount);
    FileEntry_Close((FileEntrySlot *)e->primaryFileHandle);
    e->primaryFileHandle = 0;
    return 1;
}
#pragma opt_propagation reset

void MsgGroup_FreeEntry(s32 groupIndex)
{
    MsgGroupStorage *group = &gMsgGroups[groupIndex];
    if (group->primaryDataAddress != 0) {
        Mem_FreeThunk(group->primaryDataAddress);
        group->primaryDataAddress = 0;
    }
    group->primaryByteCount = 0;
    if (group->primaryFileHandle != 0) {
        FileEntry_Close((FileEntrySlot *)group->primaryFileHandle);
        group->primaryFileHandle = 0;
    }
    group->primaryByteCount = 0;
    group->heapId = 0;
    if (group->secondaryDataAddress != 0) {
        Mem_FreeThunk(group->secondaryDataAddress);
        group->secondaryDataAddress = 0;
    }
    group->secondaryByteCount = 0;
    if (group->secondaryFileHandle != 0) {
        FileEntry_Close((FileEntrySlot *)group->secondaryFileHandle);
        group->secondaryFileHandle = 0;
    }
    group->secondaryByteCount = 0;
}

void MsgGroup_Unload(s32 groupNumber)
{
    MsgGroup_FreeEntry(MsgGroup_FindIndex((u16)(groupNumber * 1000)));
}

u32 EventMessage_MeasureMaxLineWidth(u32 byteCount, u8 *encodedText, s32 unused)
{
    u32 maxLineWidth = 0;
    u32 currentLineWidth = 0;
    u32 i = 0;
    u32 z1 = 0, z2 = 0, z3 = 0;
    goto cond;
body:
    if (encodedText[i] == 0) {
        if (maxLineWidth < currentLineWidth) maxLineWidth = currentLineWidth;
        goto end;
    }
    if (Text_IsControlCode(encodedText[i]) == 0) {
        currentLineWidth = (u8)(currentLineWidth + EventMessage_GetTokenAdvance(encodedText + i, z3));
        goto next2;
    }
    Text_GetControlArgument(encodedText + i);
    switch (Text_GetControlCode(encodedText[i])) {
    case 0:
    case 1:
        if (maxLineWidth < currentLineWidth) maxLineWidth = currentLineWidth;
        currentLineWidth = z2;
        break;
    case 10: case 11: case 12: case 13: case 15:
        currentLineWidth = (u8)(currentLineWidth + EventMessage_GetTokenAdvance(encodedText + i, z1));
        break;
    case 8:
        {
            s32 t = currentLineWidth + 12;
            if ((s32)maxLineWidth < t) maxLineWidth = (u8)t;
            currentLineWidth = 0;
        }
        break;
    case 2: case 3: case 4: case 5: case 6: case 7: case 9: case 14:
        break;
    }
    i++;
next2:
    i++;
cond:
    if (i < byteCount) goto body;
end:
    if (i == byteCount && maxLineWidth == 0) maxLineWidth = currentLineWidth;
    return maxLineWidth;
}

#pragma opt_propagation off
void Msg_CopyRecord(u32 messageId, EventMessageTextRecord *recordOut)
{
    u32 recordOffset;
    u16 *p;
    u8 *table;
    u32 recordIndex;
    s32 groupIndex;
    s32 textOffset;
    MsgGroupStorage *group;
    recordOut->ownsEncodedText = 1;
    groupIndex = MsgGroup_FindIndex(messageId);
    if (MsgGroup_GetLoadState(MsgGroup_GetNumber(groupIndex)) != 2) return;
    group = &gMsgGroups[groupIndex];
    recordIndex = (u16)FX_ModS32(messageId, 1000);
    table = (u8 *)group->primaryDataAddress;
    if (*(u16 *)table <= recordIndex) return;
    recordOffset = recordIndex * 10;
    MI_CpuCopy8(table + (recordOffset + 2), &recordOut->byteCount, 4);
    MI_CpuCopy8(table + (recordOffset + 6), &textOffset, 4);
    recordOut->segmentCount = table[(recordIndex + 1) * 10];
    recordOut->encodedText = Mem_AllocSigned(5, recordOut->byteCount);
    MI_CpuCopy8(table + textOffset, recordOut->encodedText, recordOut->byteCount);
    recordOut->reserved = 0;
    recordOut->maxLineWidth = EventMessage_MeasureMaxLineWidth(recordOut->byteCount, recordOut->encodedText, 0);
}
#pragma opt_propagation reset

void EventMessage_InitOwnedTextRecord(void *encodedText, u16 byteCount, u32 unused, EventMessageTextRecord *recordOut)
{
    void *nextSegment;
    recordOut->byteCount = byteCount;
    recordOut->segmentCount = 1;
    nextSegment = Text_GetNextSegment(encodedText);
    goto cond;
body:
    recordOut->segmentCount++;
    nextSegment = Text_GetNextSegment(nextSegment);
cond:
    if (nextSegment != 0) goto body;
    recordOut->ownsEncodedText = 1;
    recordOut->encodedText = Mem_AllocSigned(5, recordOut->byteCount);
    MI_CpuCopy8(encodedText, recordOut->encodedText, recordOut->byteCount);
    recordOut->reserved = 0;
    recordOut->maxLineWidth = EventMessage_MeasureMaxLineWidth(recordOut->byteCount, recordOut->encodedText, 0);
}

#pragma opt_propagation off

void EventMessage_InitBorrowedTextRecord(u8 *encodedText, s32 groupNumber, EventMessageTextRecord *recordOut)
{
    recordOut->ownsEncodedText = 0;
    if (MsgGroup_GetLoadState(groupNumber) != 2) {
        return;
    }
    MsgGroup_FindIndex((u16)(groupNumber * 1000));
    recordOut->byteCount = 0;
    goto cond;
body:
    ((volatile EventMessageTextRecord *)recordOut)->byteCount = ((volatile EventMessageTextRecord *)recordOut)->byteCount + 1;
cond:
    if (encodedText[recordOut->byteCount] != 0) goto body;
    recordOut->byteCount = recordOut->byteCount * 2;
    recordOut->segmentCount = 3;
    recordOut->encodedText = encodedText;
    recordOut->reserved = 0;
    recordOut->maxLineWidth = EventMessage_MeasureMaxLineWidth(recordOut->byteCount, recordOut->encodedText, recordOut->reserved);
}
#pragma opt_propagation reset

void EventMessage_ReadRecord(u8 *table, s32 unused, s32 recordIndex, EventMessageTextRecord *recordOut)
{
    u32 recordOffset;
    u32 textOffset;
    recordOffset = recordIndex * 10;
    recordOut->ownsEncodedText = 0;
    MI_CpuCopy8(&table[recordOffset + 2], &recordOut->byteCount, 4);
    MI_CpuCopy8(&table[recordOffset + 6], &textOffset, 4);
    recordOut->segmentCount = *(table + recordOffset + 10);
    recordOut->encodedText = table + textOffset;
    recordOut->reserved = 0;
    recordOut->maxLineWidth = EventMessage_MeasureMaxLineWidth(recordOut->byteCount, recordOut->encodedText, 0);
}

s32 Msg_GetString(s32 messageId, s32 *textAddressOut, s32 *out2)
{
    MsgGroupStorage *group;
    u16 recordIndex;
    u8 *table;
    u32 textOffset;
    s32 textAddress;
    if (messageId == 1) {
        if (textAddressOut != 0) {
            *textAddressOut = (s32)Text_ResolveSubstitution(0, 0);
        }
        if (out2 != 0) {
            *out2 = 0;
        }
        return (s32)Text_ResolveSubstitution(0, 0);
    }
    if (messageId == 0x32e8) {
        if (textAddressOut != 0) {
            *textAddressOut = (s32)Text_ResolveSubstitution(1, 0);
        }
        if (out2 != 0) {
            *out2 = 0;
        }
        return (s32)Text_ResolveSubstitution(1, 0);
    }
    if (MsgGroup_GetLoadState(Msg_GetGroupNumber(messageId)) != 2) {
        return 0;
    }
    group = &gMsgGroups[MsgGroup_FindIndex(messageId)];
    recordIndex = FX_ModS32(messageId, 1000);
    table = (u8 *)group->primaryDataAddress;
    if (*(u16 *)table <= recordIndex) {
        return 0;
    }
    MI_CpuCopy8(table + (recordIndex * 10 + 6), &textOffset, 4);
    textAddress = (s32)(group->primaryDataAddress + textOffset);
    if (textAddressOut != 0) {
        *textAddressOut = textAddress;
    }
    return textAddress;
}

u8 *Msg_GetStringFromTable(u8 *table, s32 recordIndex)
{
    u32 textOffset;
    MI_CpuCopy8(table + 6 + recordIndex * 10, &textOffset, 4);
    return table + textOffset;
}

#pragma opt_propagation off

s32 Msg_GetEncodedByteLength(s32 messageId)
{
    MsgGroupStorage *group;
    u16 recordIndex;
    u8 *table;
    u32 byteCount;
    s32 groupIndex;
    if (messageId == 1) {
        return Text_GetLineLength(Text_ResolveSubstitution(0, 0));
    }
    if (messageId == 0x32e8) {
        return Text_GetLineLength(Text_ResolveSubstitution(1, 0));
    }
    groupIndex = MsgGroup_FindIndex(messageId);
    if (MsgGroup_GetLoadState(MsgGroup_GetNumber(groupIndex)) != 2) {
        return 0;
    }
    group = &gMsgGroups[groupIndex];
    recordIndex = FX_ModS32(messageId, 1000);
    table = (u8 *)group->primaryDataAddress;
    if (*(u16 *)table <= recordIndex) {
        return 0;
    }
    MI_CpuCopy8(table + (recordIndex * 10 + 2), &byteCount, 4);
    return byteCount - 1;
}
#pragma opt_propagation reset

s32 EventMessage_GetTokenAdvance(u8 *encodedToken, s32 unused)
{
    s32 r4;
    u32 glyphRecordOffset;
    r4 = *encodedToken;
    if (encodedToken == 0) {
        return 0;
    }
    if (Text_IsControlCode(r4) != 0) {
        r4 = Text_GetControlArgument(encodedToken);
        switch (Text_GetControlCode(*encodedToken) - 10) {
        case 0:
            return Text_GetLineWidth(Text_ResolveSubstitution(r4, 0), 0);
        case 2:
            return -r4;
        case 3:
            return r4;
        case 1:
            return Text_GetInlineGraphicWidth(r4);
        case 5:
            if (r4 == 0) {
                return 6;
            }
            return 0;
        default:
            return 0;
        }
    }
    MI_CpuCopy8(gTextFontPaletteBlockCount.glyphTable + ((u8)(r4 - 1) * 4 + 2), &glyphRecordOffset, 4);
    return gTextFontPaletteBlockCount.glyphWidthTable[*(u16 *)(gTextFontPaletteBlockCount.glyphTable + glyphRecordOffset + 2) + 2];
}

u8 Text_GetLineWidth(u8 *encodedText, s32 unused)
{
    u32 byteIndex = 0;
    u32 lineWidth = 0;
    if (encodedText == 0) {
        return 0;
    }
    goto cond;
body:
    lineWidth += EventMessage_GetTokenAdvance(encodedText + byteIndex, 0);
    if (Text_IsControlCode(encodedText[byteIndex]) != 0) {
        byteIndex++;
    }
    byteIndex++;
cond:
    if (encodedText[byteIndex] != 0 && Text_ControlCodeEquals(encodedText[byteIndex], 0) == 0 && Text_ControlCodeEquals(encodedText[byteIndex], 1) == 0) goto body;
    return lineWidth;
}

#pragma opt_propagation off

s32 Msg_MeasureMaxLineWidth(s32 messageId, s32 arg)
{
    s32 substitutionText;
    MsgGroupStorage *e;
    u16 recordIndex;
    u8 *table;
    u32 byteCount;
    u32 recordOffset;
    u32 textOffset;
    if (messageId == 1) {
        substitutionText = (s32)Text_ResolveSubstitution(0, 0);
        byteCount = Msg_GetEncodedByteLength(messageId) + 1;
        return EventMessage_MeasureMaxLineWidth(byteCount, (u8 *)substitutionText, 0);
    }
    if (messageId == 0x32e8) {
        substitutionText = (s32)Text_ResolveSubstitution(1, 0);
        byteCount = Msg_GetEncodedByteLength(messageId) + 1;
        return EventMessage_MeasureMaxLineWidth(byteCount, (u8 *)substitutionText, 0);
    }
    e = (MsgGroupStorage *)MsgGroup_FindIndex(messageId);
    if (MsgGroup_GetLoadState(MsgGroup_GetNumber((s32)e)) != 2) {
        return 0;
    }
    e = &gMsgGroups[(s32)e];
    recordIndex = FX_ModS32(messageId, 1000);
    table = (u8 *)e->primaryDataAddress;
    if (*(u16 *)table <= recordIndex) {
        return 0;
    }
    recordOffset = recordIndex * 10;
    MI_CpuCopy8(table + (recordOffset + 2), &byteCount, 4);
    MI_CpuCopy8(table + (recordOffset + 6), &textOffset, 4);
    return EventMessage_MeasureMaxLineWidth(byteCount, table + textOffset, arg);
}
#pragma opt_propagation reset

s32 Text_GetFormattedValueWidth(s32 fmt, ...)
{
    u8 encodedText[0x40];
    TextFormattedValueRequest valueFormat;
    MI_CpuFill8(&valueFormat, 0, 0x18);
    valueFormat.formatType = 2;
    valueFormat.operand = (u8 *)&fmt;
    Text_FormatEncodedValue(encodedText, &valueFormat);
    return Text_GetLineWidth(encodedText, 0);
}

void SaveData_SetMetadataTextFromMessage(void)
{
    SaveMetadata *saveMetadata;
    MsgGroupStorage *group;
    s32 groupIndex;
    u16 recordIndex;
    u32 textOffset;
    saveMetadata = SaveData_GetMetadata();
    groupIndex = MsgGroup_FindIndex(1);
    recordIndex = FX_ModS32(1, 1000);
    group = &gMsgGroups[groupIndex];
    MI_CpuCopy8((u8 *)group->primaryDataAddress + (recordIndex * 10 + 6), &textOffset, 4);
    Text_Copy(saveMetadata->nameEntryModeZeroText, (u8 *)group->primaryDataAddress + textOffset);
}

#pragma opt_propagation off

void SaveData_InitializeMetadataText(void)
{
    SaveMetadata *saveMetadata;
    MsgGroupStorage *e;
    s32 groupNumber;
    u16 recordIndex;
    u32 loadedTextOffset;
    u32 textOffset;
    saveMetadata = SaveData_GetMetadata();
    e = (MsgGroupStorage *)MsgGroup_FindIndex(0x32e8);
    groupNumber = MsgGroup_GetNumber((s32)e);
    recordIndex = FX_ModS32(0x32e8, 1000);
    e = &gMsgGroups[(s32)e];
    if (MsgGroup_GetLoadState(groupNumber) != 2) {
        MsgGroup_LoadBlocking(8, 13);
        MI_CpuCopy8((u8 *)e->primaryDataAddress + (recordIndex * 10 + 6), &loadedTextOffset, 4);
        Text_Copy(saveMetadata->nameEntryModeOneText, (u8 *)e->primaryDataAddress + loadedTextOffset);
        MsgGroup_Unload(13);
        return;
    }
    MI_CpuCopy8((u8 *)e->primaryDataAddress + (recordIndex * 10 + 6), &textOffset, 4);
    Text_Copy(saveMetadata->nameEntryModeOneText, (u8 *)e->primaryDataAddress + textOffset);
}
#pragma opt_propagation reset
