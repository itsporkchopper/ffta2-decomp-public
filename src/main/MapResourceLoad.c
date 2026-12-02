#include "assert_size.h"
#include "types.h"

typedef struct {
    u16 mapId;
    u8 textureEntryCount, paletteEntryCount;
    u32 textureTransferByteCount;
    u16 paletteTransferByteCount;
    u8 pad[10];
} MapControlLoadRecord;
SYSTEM_DATA_ASSERT_SIZE(MapControlLoadRecord, 0x14);

typedef struct {
    u8 headerPrefix[0x11];
    u8 mapRecordCount;
    u8 headerTail[2];
    MapControlLoadRecord mapRecords[];
} MapControlLoadTableView;
SYSTEM_DATA_ASSERT_SIZE(MapControlLoadTableView, 0x14);

typedef struct {
    u16 loadState;
    u16 mapId;
    u8 paletteVariantSelector;
    u8 requestByte5, requestByte6;
    u8 cursorTileX;
    u8 p8[4];
    union { u32 word; struct { s32 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, hasEnvironmentSelection : 1, b6 : 1, b7 : 1, texturePaletteReloadRequested : 1, rest : 23; } bits; } runtimeFlags;
    u8 tileBoundsAndHighlightState[0x20 - 0x10];
    u8 mapResourceStatePrefix[0xd4 - 0x20];
    u32 textureDestinationOffset, textureFileByteCount;
    u8 pdc[4];
    u16 paletteDestinationOffset, paletteFileByteCount;
    u8 pe4[0xf4 - 0xe4];
    void *tileDataSection;
    u8 pf8[0x104 - 0xf8];
    u32 environmentSection;
    u8 p108[8];
    u8 environmentContextStorage[0x1a8 - 0x110];
    u16 mapRecordIndex, paletteTransferByteCount;
    u8 pac[0x1ac - 0x1ac];
    u32 textureTransferByteCount, lastTransferSource, lastTransferDestination, transferByteOffset, mapDataBuffer, textureReadBuffer, paletteReadBuffer;
    u8 fileLoadRecordsPrefix[4];
} MapResourceLoadContextPrefix;
typedef struct {
    MapResourceLoadContextPrefix *context;
    s32 controlDataLoaded;
    s32 archiveIndexesLoaded;
} MapResourceLoadControl;

MapControlLoadTableView *gMapControlData;
s32 gMapDataArchiveIndex;
s32 gMapTextureArchiveIndex;
s32 gMapPaletteArchiveIndex;
MapResourceLoadControl gMapControl;


#pragma push
extern char gMapCtrlAsyncPath[], gMapDataIndexAsyncPath[], gMapTextureIndexAsyncPath[], gMapPaletteIndexAsyncPath[], gMapDataEntryPathFormatStorage[], gMapDataArchivePath[], gMapTextureEntryPathFormatStorage[], gMapAlternateTextureArchivePathStorage[], gMapTextureDataArchivePath[], gMapPaletteEntryPathFormatStorage[], gMapPaletteDataArchivePath[];
extern s32 FileEntry_QueueAllocatedRead(void *, s32, s32, void *);
extern s32 FileEntry_PollFourLoadRecords(void *);
extern s32 FileEntry_QueuePackedAllocatedRead();
extern s32 TransferQueue_QueueNextChunk(u32 transferKind, u32 destination, u32 sourceBuffer, u32 totalByteCount, u32 *transferByteOffset);
extern void OS_SPrintf(void *, void *, ...);
extern BOOL GraphicsTransferQueue_ContainsTransfer(u32 sourceBuffer, u32 destination);
extern void Mem_Free(void *);
extern void Map_InitializeResourceSectionsAndAnimations(void *, u32);
extern s32 Scene3D_InitializeEnvironmentContext(void *, u32, void *);
extern s32 Scene3D_IsEnvironmentReadyToActivate(void);
extern void Map_InitializeTileBoundsAndHighlightGrid(void *, void *);
extern void Map_FindInitialCursorTile(void *);
extern void Scene3D_ActivateEnvironmentIfReady(void);

static inline void fr(void *allocation) { if (allocation) Mem_Free(allocation); }

#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#pragma opt_propagation off
#pragma opt_loop_invariants off
static inline s32 idle(MapResourceLoadContextPrefix *loadContext, s32 fallbackResult)
{
    return (FileEntry_PollFourLoadRecords(loadContext->fileLoadRecordsPrefix) == 0) ? 1 : fallbackResult;
}

s32 Map_StepResourceLoadState(void)
{
    s32 stopStepping = 0;
    s32 r5, r6;
    u8 mapEntryPathScratch[0x40];
    u8 textureEntryPathScratch[0x40];
    u8 paletteEntryPathScratch[0x40];
    s32 textureReadByteCount;
    s32 paletteReadByteCount;
    if (gMapControl.context == 0) return 1;
    switch (gMapControl.context->loadState) {
    case 0:
        if (gMapControl.controlDataLoaded != 0) gMapControl.context->loadState = 2;
        if ((void *)gMapControlData == 0) gMapControlData = (MapControlLoadTableView *)FileEntry_QueueAllocatedRead(gMapControl.context->fileLoadRecordsPrefix, 6, (s32)gMapCtrlAsyncPath, 0);
        if ((void *)gMapControlData != 0) gMapControl.context->loadState = 1;
        break;
    case 1:
        if (idle(gMapControl.context, stopStepping) == 0) {
            stopStepping = 1;
        } else {
            gMapControl.controlDataLoaded = 1;
            gMapControl.context->loadState = 2;
        }
        break;
    case 2:
        stopStepping = 1;
        break;
    case 3:
        r5 = stopStepping;
        r6 = stopStepping;
        if (gMapControl.archiveIndexesLoaded != 0) {
            if (gMapControl.context->runtimeFlags.bits.texturePaletteReloadRequested != 0) gMapControl.context->loadState = 6;
            else gMapControl.context->loadState = 5;
        } else {
            if (gMapDataArchiveIndex == 0) gMapDataArchiveIndex = FileEntry_QueueAllocatedRead(gMapControl.context->fileLoadRecordsPrefix, stopStepping, (s32)gMapDataIndexAsyncPath, (void *)stopStepping);
            if (gMapDataArchiveIndex != 0) stopStepping = 1;
            if (gMapTextureArchiveIndex == 0) gMapTextureArchiveIndex = FileEntry_QueueAllocatedRead(gMapControl.context->fileLoadRecordsPrefix, 0, (s32)gMapTextureIndexAsyncPath, 0);
            if (gMapTextureArchiveIndex != 0) r5 = 1;
            if (gMapPaletteArchiveIndex == 0) gMapPaletteArchiveIndex = FileEntry_QueueAllocatedRead(gMapControl.context->fileLoadRecordsPrefix, 0, (s32)gMapPaletteIndexAsyncPath, 0);
            if (gMapPaletteArchiveIndex != 0) r6 = 1;
            if (stopStepping != 0 && r5 != 0 && r6 != 0) gMapControl.context->loadState = 4;
            stopStepping = 1;
        }
        break;
    case 4:
        if (idle(gMapControl.context, stopStepping) != 0) {
            gMapControl.archiveIndexesLoaded = 1;
            if (gMapControl.context->runtimeFlags.bits.texturePaletteReloadRequested != 0) gMapControl.context->loadState = 6;
            else gMapControl.context->loadState = 5;
        } else {
            stopStepping = 1;
        }
        break;
    case 5:
        if (gMapControl.context->mapDataBuffer != 0) {
            if (idle(gMapControl.context, stopStepping) == 0) stopStepping = 1;
            else gMapControl.context->loadState = 6;
        } else {
            r6 = gMapControl.context->mapRecordIndex;
            OS_SPrintf(mapEntryPathScratch, gMapDataEntryPathFormatStorage, r6);
            r5 = (s32)gMapControl.context;
            gMapControl.context->mapDataBuffer = FileEntry_QueuePackedAllocatedRead(((MapResourceLoadContextPrefix *)r5)->fileLoadRecordsPrefix, 6, gMapDataArchiveIndex, gMapDataArchivePath, r6, 0);
        }
        break;
    case 6:
        if (gMapControl.context->textureReadBuffer != 0) {
            if (idle(gMapControl.context, stopStepping) == 0) stopStepping = 1;
            else gMapControl.context->loadState = 7;
        } else {
            r5 = stopStepping;
            r6 = stopStepping;
            goto c6;
        l6:
            r5 += gMapControlData->mapRecords[r6].textureEntryCount;
            r6++;
        c6:
            if (r6 < ((volatile MapResourceLoadContextPrefix *)gMapControl.context)->mapRecordIndex) goto l6;
            OS_SPrintf(textureEntryPathScratch, gMapTextureEntryPathFormatStorage, r5);
            r6 = (s32)gMapControl.context;
            if (((MapResourceLoadContextPrefix *)r6)->runtimeFlags.bits.texturePaletteReloadRequested != 0) {
                gMapControl.context->textureReadBuffer = FileEntry_QueuePackedAllocatedRead(((MapResourceLoadContextPrefix *)r6)->fileLoadRecordsPrefix, 5, gMapTextureArchiveIndex, gMapAlternateTextureArchivePathStorage, r5, &textureReadByteCount);
            } else {
                gMapControl.context->textureReadBuffer = FileEntry_QueuePackedAllocatedRead(((MapResourceLoadContextPrefix *)r6)->fileLoadRecordsPrefix, 6, gMapTextureArchiveIndex, gMapTextureDataArchivePath, r5, &textureReadByteCount);
            }
            gMapControl.context->textureFileByteCount = textureReadByteCount;
        }
        break;
    case 7:
        if (gMapControl.context->paletteReadBuffer != 0) {
            if (idle(gMapControl.context, stopStepping) == 0) stopStepping = 1;
            else gMapControl.context->loadState = 8;
        } else {
            s32 palettePrefixRecordIndex;
            r5 = stopStepping;
            palettePrefixRecordIndex = stopStepping;
            goto c7;
        l7:
            r5 += gMapControlData->mapRecords[palettePrefixRecordIndex].paletteEntryCount;
            palettePrefixRecordIndex++;
        c7:
            if (palettePrefixRecordIndex < ((volatile MapResourceLoadContextPrefix *)gMapControl.context)->mapRecordIndex) goto l7;
            if (gMapControl.context->paletteVariantSelector < (*(MapControlLoadTableView * volatile *)&gMapControlData)->mapRecords[palettePrefixRecordIndex].paletteEntryCount) r5 += gMapControl.context->paletteVariantSelector;
            OS_SPrintf(paletteEntryPathScratch, gMapPaletteEntryPathFormatStorage, r5);
            r6 = (s32)gMapControl.context;
            gMapControl.context->paletteReadBuffer = FileEntry_QueuePackedAllocatedRead(((MapResourceLoadContextPrefix *)r6)->fileLoadRecordsPrefix, 5, gMapPaletteArchiveIndex, gMapPaletteDataArchivePath, r5, &paletteReadByteCount);
            gMapControl.context->paletteFileByteCount = paletteReadByteCount;
        }
        break;
    case 8:
        gMapControl.context->lastTransferSource = 0;
        gMapControl.context->transferByteOffset = 0;
        gMapControl.context->textureTransferByteCount = gMapControlData->mapRecords[gMapControl.context->mapRecordIndex].textureTransferByteCount;
        gMapControl.context->loadState = 9;
        break;
    case 9:
        if (gMapControl.context->lastTransferSource != 0) {
            if (GraphicsTransferQueue_ContainsTransfer(gMapControl.context->lastTransferSource, gMapControl.context->lastTransferDestination) != 0) { stopStepping = 1; break; }
        }
        gMapControl.context->lastTransferSource = gMapControl.context->textureReadBuffer + gMapControl.context->transferByteOffset;
        gMapControl.context->lastTransferDestination = gMapControl.context->textureDestinationOffset + gMapControl.context->transferByteOffset;
        if (TransferQueue_QueueNextChunk(0, gMapControl.context->textureDestinationOffset, gMapControl.context->textureReadBuffer, gMapControl.context->textureTransferByteCount, &gMapControl.context->transferByteOffset) != 0) {
            gMapControl.context->transferByteOffset = 0;
            gMapControl.context->paletteTransferByteCount = gMapControlData->mapRecords[gMapControl.context->mapRecordIndex].paletteTransferByteCount;
            gMapControl.context->loadState = 10;
        }
        break;
    case 10:
        if (gMapControl.context->lastTransferSource != 0) {
            if (GraphicsTransferQueue_ContainsTransfer(gMapControl.context->lastTransferSource, gMapControl.context->lastTransferDestination) != 0) { stopStepping = 1; break; }
        }
        gMapControl.context->lastTransferSource = gMapControl.context->paletteReadBuffer + gMapControl.context->transferByteOffset;
        gMapControl.context->lastTransferDestination = gMapControl.context->paletteDestinationOffset + gMapControl.context->transferByteOffset;
        if (TransferQueue_QueueNextChunk(1, gMapControl.context->paletteDestinationOffset, gMapControl.context->paletteReadBuffer, gMapControl.context->paletteTransferByteCount, &gMapControl.context->transferByteOffset) != 0) {
            gMapControl.context->loadState = 11;
        }
        break;
    case 11:
        if (gMapControl.context->lastTransferSource != 0) {
            if (GraphicsTransferQueue_ContainsTransfer(gMapControl.context->lastTransferSource, gMapControl.context->lastTransferDestination) != 0) { stopStepping = 1; break; }
        }
        if (gMapControl.context->textureReadBuffer != 0) { fr((void *)gMapControl.context->textureReadBuffer); gMapControl.context->textureReadBuffer = 0; }
        if (gMapControl.context->paletteReadBuffer != 0) { fr((void *)gMapControl.context->paletteReadBuffer); gMapControl.context->paletteReadBuffer = 0; }
        gMapControl.context->lastTransferSource = 0;
        if (gMapControl.context->runtimeFlags.bits.texturePaletteReloadRequested == 0) {
            gMapControl.context->loadState = 12;
        } else {
            gMapControl.context->loadState = 0x10;
            stopStepping = 1;
            gMapControl.context->runtimeFlags.bits.texturePaletteReloadRequested = 0;
        }
        break;
    case 12:
        Map_InitializeResourceSectionsAndAnimations(gMapControl.context->mapResourceStatePrefix, gMapControl.context->mapDataBuffer);
        gMapControl.context->loadState = 13;
        break;
    case 13:
        gMapControl.context->runtimeFlags.bits.hasEnvironmentSelection = Scene3D_InitializeEnvironmentContext(gMapControl.context->environmentContextStorage, gMapControl.context->environmentSection, &gMapControl.context->paletteVariantSelector) & 1;
        if (gMapControl.context->runtimeFlags.bits.hasEnvironmentSelection != 0) gMapControl.context->loadState = 14;
        else gMapControl.context->loadState = 15;
        break;
    case 14:
        if (Scene3D_IsEnvironmentReadyToActivate() == 0) {
            stopStepping = 1;
        } else {
            gMapControl.context->loadState = 15;
        }
        break;
    case 15:
        Map_InitializeTileBoundsAndHighlightGrid((u8 *)gMapControl.context + 0x10, gMapControl.context->tileDataSection);
        Map_FindInitialCursorTile((u8 *)gMapControl.context + 7);
        if (gMapControl.context->runtimeFlags.bits.hasEnvironmentSelection != 0) Scene3D_ActivateEnvironmentIfReady();
        stopStepping = 1;
        gMapControl.context->loadState = 0x10;
        break;
    default:
        break;
    }
    return stopStepping;
}
#pragma pop

extern u8 gMapCtrlSyncPath[], gMapDataIndexSyncPath[], gMapTextureIndexSyncPath[], gMapPaletteIndexSyncPath[];
extern s32 FileEntry_LoadAllocatedBlocking(u32 pathAddress);
void Map_LoadControlFilesBlocking(void)
{
    gMapControlData = (MapControlLoadTableView *)FileEntry_LoadAllocatedBlocking((u32)gMapCtrlSyncPath);
    gMapDataArchiveIndex = FileEntry_LoadAllocatedBlocking((u32)gMapDataIndexSyncPath);
    gMapTextureArchiveIndex = FileEntry_LoadAllocatedBlocking((u32)gMapTextureIndexSyncPath);
    gMapPaletteArchiveIndex = FileEntry_LoadAllocatedBlocking((u32)gMapPaletteIndexSyncPath);
    gMapControl.controlDataLoaded = 1;
    gMapControl.archiveIndexesLoaded = 1;
}

extern s32 Map_IsInitialized(void);
extern s32 Map_IsInitializationPending(void);
extern void *Mem_AllocFromHeap(s32, s32, s32, s32);
extern void MI_CpuFill8(void *, s32, s32);
extern void Map_ResetViewAndRenderState(void);
void Map_InitContext(void)
{
    void *loadContext;
    if (Map_IsInitialized() != 0) return;
    if (Map_IsInitializationPending() != 0) return;
    loadContext = Mem_AllocFromHeap(6, 0x1e8, 5, 1);
    MI_CpuFill8(loadContext, 0, 0x1e8);
    gMapControl.context = loadContext;
    Map_ResetViewAndRenderState();
    if (gMapControl.controlDataLoaded != 0) gMapControl.context->loadState = 2;
}

BOOL Map_IsInitialized(void)
{
    if (gMapControl.context == 0) return 0;
    return gMapControl.context->loadState >= 2;
}

extern s32 Map_IsContextMissing(void);
extern s32 Map_IsUnloadedOrUninitialized(void);
extern void Map_RequestUnload(void);
void Map_ReleaseContext(void)
{
    if (Map_IsContextMissing() != 0) return;
    if (Map_IsUnloadedOrUninitialized() == 0) {
        Map_RequestUnload();
        gMapControl.context->runtimeFlags.word |= 2;
    } else {
        if (gMapControl.context != 0) Mem_Free(gMapControl.context);
        gMapControl.context = 0;
    }
}

BOOL Map_IsContextMissing(void)
{
    return gMapControl.context == 0;
}

extern void Map_RequestLoad(u16 mapId, u8 *requestBytes);
void Map_RequestDefaultLoad(u16 mapId)
{
    Map_RequestLoad(mapId, 0);
}

#pragma push

static inline void set1(u16 mapId, u8 *requestBytes)
{
    gMapControl.context->mapId = mapId;
    if (requestBytes != 0) {
        gMapControl.context->paletteVariantSelector = requestBytes[0];
        gMapControl.context->requestByte5 = requestBytes[1];
        gMapControl.context->requestByte6 = requestBytes[2];
    } else {
        gMapControl.context->paletteVariantSelector = 0;
        gMapControl.context->requestByte5 = 0;
        gMapControl.context->requestByte6 = 0xff;
    }
}

#pragma opt_strength_reduction off
#pragma opt_propagation off
#pragma opt_loop_invariants off
void Map_RequestLoad(u16 mapId, u8 *requestBytes)
{
    s32 mapRecordIndex;
    if (Map_IsInitialized() == 0) return;
    if (Map_IsUnloadedOrUninitialized() == 0) return;
    set1(mapId, requestBytes);
    if (gMapControl.context->requestByte5 == 4) gMapControl.context->requestByte5 = 0;
    mapRecordIndex = 0;
    gMapControl.context->mapRecordIndex = mapRecordIndex;
    goto cond;
body:
    if (gMapControl.context->mapId == gMapControlData->mapRecords[mapRecordIndex].mapId) {
        gMapControl.context->mapRecordIndex = mapRecordIndex;
        goto done;
    }
    mapRecordIndex++;
cond:
    if (mapRecordIndex < gMapControlData->mapRecordCount) goto body;
done:
    gMapControl.context->loadState = 3;
}
#pragma pop

// linker-alias: gMapDataIndexAsyncPath gMapCtrlAsyncPath 0x14 .data
// linker-alias: gMapTextureIndexAsyncPath gMapCtrlAsyncPath 0x28 .data
// linker-alias: gMapPaletteIndexAsyncPath gMapCtrlAsyncPath 0x3c .data
// linker-alias: gMapDataEntryPathFormatStorage gMapCtrlAsyncPath 0x54 .data
// linker-alias: gMapDataArchivePath gMapCtrlAsyncPath 0x68 .data
// linker-alias: gMapTextureEntryPathFormatStorage gMapCtrlAsyncPath 0x7c .data
// linker-alias: gMapAlternateTextureArchivePathStorage gMapCtrlAsyncPath 0x90 .data
// linker-alias: gMapTextureDataArchivePath gMapCtrlAsyncPath 0xa4 .data
// linker-alias: gMapPaletteEntryPathFormatStorage gMapCtrlAsyncPath 0xb8 .data
// linker-alias: gMapPaletteDataArchivePath gMapCtrlAsyncPath 0xcc .data
// linker-alias: gMapCtrlSyncPath gMapCtrlAsyncPath 0xe4 .data
// linker-alias: gMapDataIndexSyncPath gMapCtrlAsyncPath 0xf8 .data
// linker-alias: gMapTextureIndexSyncPath gMapCtrlAsyncPath 0x10c .data
// linker-alias: gMapPaletteIndexSyncPath gMapCtrlAsyncPath 0x120 .data

char gMapCtrlAsyncPath[312] =
    "map/rom/MapCtrl.bin" "\0"
    "map/rom/MapData.idx" "\0"
    "map/rom/TexData.idx" "\0"
    "map/rom/PlttData.idx" "\0\0\0\0"
    "map/rom/Map%04d.bin" "\0"
    "map/rom/MapData.dat" "\0"
    "map/rom/Map%04d.tex" "\0"
    "map/rom/TexData.dat" "\0"
    "map/rom/TexData.dat" "\0"
    "map/rom/Map%04d.pal" "\0"
    "map/rom/PlttData.dat" "\0\0\0\0"
    "map/rom/MapCtrl.bin" "\0"
    "map/rom/MapData.idx" "\0"
    "map/rom/TexData.idx" "\0"
    "map/rom/PlttData.idx";
