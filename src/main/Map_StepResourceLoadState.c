#include "types.h"
typedef struct { u16 mapId; u8 textureEntryCount, paletteEntryCount; u32 textureTransferByteCount; u16 paletteTransferByteCount; u8 pad[10]; } MapControlLoadRecord;
typedef struct { u8 hdr[0x14]; MapControlLoadRecord mapRecords[1]; } MapControlLoadTableView;
typedef struct {
    u16 loadState;
    u8 p2[2];
    u8 paletteVariantSelector;
    u8 p5[2];
    u8 cursorTileX;
    u8 p8[4];
    struct { s32 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, hasEnvironmentSelection : 1, b6 : 1, b7 : 1, texturePaletteReloadRequested : 1, rest : 23; } runtimeFlags;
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
extern struct { MapResourceLoadContextPrefix *context; s32 controlDataLoaded; s32 archiveIndexesLoaded; } gMapControl;
extern MapControlLoadTableView *gMapControlData;
extern s32 gMapDataArchiveIndex, gMapTextureArchiveIndex, gMapPaletteArchiveIndex;
extern u8 gMapCtrlAsyncPath[], gMapDataIndexAsyncPath[], gMapTextureIndexAsyncPath[], gMapPaletteIndexAsyncPath[], gMapDataEntryPathFormatStorage[], gMapDataArchivePath[], gMapTextureEntryPathFormatStorage[], gMapAlternateTextureArchivePathStorage[], gMapTextureDataArchivePath[], gMapPaletteEntryPathFormatStorage[], gMapPaletteDataArchivePath[];
extern s32 FileEntry_QueueAllocatedRead(void *, s32, s32, void *);
extern s32 FileEntry_PollFourLoadRecords(void *);
extern s32 FileEntry_QueuePackedAllocatedRead();
extern s32 TransferQueue_QueueNextChunk();
extern void OS_SPrintf(void *, void *, ...);
extern s32 GraphicsTransferQueue_ContainsTransfer(s32, s32);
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
            if (gMapControl.context->runtimeFlags.texturePaletteReloadRequested != 0) gMapControl.context->loadState = 6;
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
            if (gMapControl.context->runtimeFlags.texturePaletteReloadRequested != 0) gMapControl.context->loadState = 6;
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
            if (((MapResourceLoadContextPrefix *)r6)->runtimeFlags.texturePaletteReloadRequested != 0) {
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
        if (gMapControl.context->runtimeFlags.texturePaletteReloadRequested == 0) {
            gMapControl.context->loadState = 12;
        } else {
            gMapControl.context->loadState = 0x10;
            stopStepping = 1;
            gMapControl.context->runtimeFlags.texturePaletteReloadRequested = 0;
        }
        break;
    case 12:
        Map_InitializeResourceSectionsAndAnimations(gMapControl.context->mapResourceStatePrefix, gMapControl.context->mapDataBuffer);
        gMapControl.context->loadState = 13;
        break;
    case 13:
        gMapControl.context->runtimeFlags.hasEnvironmentSelection = Scene3D_InitializeEnvironmentContext(gMapControl.context->environmentContextStorage, gMapControl.context->environmentSection, &gMapControl.context->paletteVariantSelector) & 1;
        if (gMapControl.context->runtimeFlags.hasEnvironmentSelection != 0) gMapControl.context->loadState = 14;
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
        if (gMapControl.context->runtimeFlags.hasEnvironmentSelection != 0) Scene3D_ActivateEnvironmentIfReady();
        stopStepping = 1;
        gMapControl.context->loadState = 0x10;
        break;
    default:
        break;
    }
    return stopStepping;
}
