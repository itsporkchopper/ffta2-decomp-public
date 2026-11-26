#include "types.h"
extern u8 gMapCtrlSyncPath[], gMapDataIndexSyncPath[], gMapTextureIndexSyncPath[], gMapPaletteIndexSyncPath[];
extern void *gMapControlData, *gMapDataArchiveIndex, *gMapTextureArchiveIndex, *gMapPaletteArchiveIndex;
extern struct { void *p; s32 a; s32 b; } gMapControl;
extern void *FileEntry_LoadAllocatedBlocking(void *);
void Map_LoadControlFilesBlocking(void)
{
    gMapControlData = FileEntry_LoadAllocatedBlocking(gMapCtrlSyncPath);
    gMapDataArchiveIndex = FileEntry_LoadAllocatedBlocking(gMapDataIndexSyncPath);
    gMapTextureArchiveIndex = FileEntry_LoadAllocatedBlocking(gMapTextureIndexSyncPath);
    gMapPaletteArchiveIndex = FileEntry_LoadAllocatedBlocking(gMapPaletteIndexSyncPath);
    gMapControl.a = 1;
    gMapControl.b = 1;
}
