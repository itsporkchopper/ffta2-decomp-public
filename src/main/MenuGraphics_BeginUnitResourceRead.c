#include "menu_graphics_unit_resource_io.h"
#include "menu_graphics_unit_resource.h"

extern char gMenuGraphicsSubDisplayTransitionOffsetX[];
extern char gAtlPakPath[];
extern char abs_00000101[];
extern char abs_00000102[];
extern char abs_00000103[];
extern u32 Unit_GetProperty(void *unit, u32 propertyId);
extern s32 Unit_TestFlagSafe(void *unit, u32 flagIndex);
extern s32 Unit_GetDataProperty(void *unit, u32 propertyId);
extern u32 MenuGraphics_FindUnitResourceBufferIndex(void *unit);
extern void FileEntry_Close(void *slot);
extern void *FileEntry_OpenPacked(void *packedIndex, void *archivePathAddress, s32 entryIndex, s32 queuePartition);
extern u32 FileEntry_GetSize(FileEntrySlot *entry);
extern s32 Mem_AllocSigned(s32 heapId, s32 signedSize);
extern void FileEntry_StartRead(void *entry, s32 destinationAddress, s32 byteCount);
static inline s32 f80(void *o) { return (Unit_GetProperty(o, 8) & 0x80) != 0; }
static inline s32 f1(void *o) { return (Unit_GetProperty(o, 8) & 1) != 0; }
u8 *MenuGraphics_BeginUnitResourceRead(void *unit, FileEntrySlot **fileEntryInOut, u32 *readByteCountOut, u8 *readBuffer)
{
    s32 archiveEntryIndex;
    if (!f80(unit)) return 0;
    if (f1(unit)) {
        archiveEntryIndex = Unit_GetDataProperty(unit, 0xb4);
    } else {
        archiveEntryIndex = Unit_GetDataProperty(unit, 0xb3);
    }
    if (archiveEntryIndex != 0) archiveEntryIndex--;
    if (Unit_TestFlagSafe(unit, 2) != 0) {
        switch (Unit_GetProperty(unit, 6)) {
        case 0x68: archiveEntryIndex = 0xfe; break;
        case 0x69: archiveEntryIndex = 0xff; break;
        case 0x6a: archiveEntryIndex = (s32)abs_00000101; break;
        case 0x6b: archiveEntryIndex = (s32)abs_00000102; break;
        case 0x6c: archiveEntryIndex = (s32)abs_00000103; break;
        case 0x6d: archiveEntryIndex = 0x104; break;
        }
    } else if (Unit_TestFlagSafe(unit, 0xb) != 0) {
        archiveEntryIndex = f1(unit) ? 0xfa : 0xf9;
    } else if (Unit_TestFlagSafe(unit, 0xe) != 0) {
        if (Unit_GetDataProperty(unit, 0x7e) == 0) {
            archiveEntryIndex = 0xfc;
        } else if (Unit_GetDataProperty(unit, 0x7e) == 1) {
            archiveEntryIndex = 0xfd;
        }
    }
    if (Unit_TestFlagSafe(unit, 3) != 0) {
        gMenuGraphicsUnitResourceState->resources.unitResourceEntries[MenuGraphics_FindUnitResourceBufferIndex(unit)].resourceFlags.bits.useAlternateImage = 1;
    } else {
        gMenuGraphicsUnitResourceState->resources.unitResourceEntries[MenuGraphics_FindUnitResourceBufferIndex(unit)].resourceFlags.bits.useAlternateImage = 0;
    }
    if (*fileEntryInOut != 0) {
        FileEntry_Close(*fileEntryInOut);
        *fileEntryInOut = 0;
    }
    *fileEntryInOut = FileEntry_OpenPacked(*(void **)(gMenuGraphicsSubDisplayTransitionOffsetX + 8), gAtlPakPath, archiveEntryIndex, 1);
    *readByteCountOut = FileEntry_GetSize(*fileEntryInOut);
    if (readBuffer == 0) {
        readBuffer = (u8 *)Mem_AllocSigned(5, *readByteCountOut);
    }
    FileEntry_StartRead(*fileEntryInOut, (s32)readBuffer, *readByteCountOut);
    return readBuffer;
}
