#include "types.h"
extern u8 gMapCtrlSyncPath[], gMapDataIndexSyncPath[], gMapTextureIndexSyncPath[], gMapPaletteIndexSyncPath[];
extern void *gMapControlData, *gMapDataArchiveIndex, *gMapTextureArchiveIndex, *gMapPaletteArchiveIndex;
extern struct { void *p; s32 a; s32 b; } gMapControl;
extern void *func_0208aca4(void *);
void Map_LoadControlFilesBlocking(void)
{
    gMapControlData = func_0208aca4(gMapCtrlSyncPath);
    gMapDataArchiveIndex = func_0208aca4(gMapDataIndexSyncPath);
    gMapTextureArchiveIndex = func_0208aca4(gMapTextureIndexSyncPath);
    gMapPaletteArchiveIndex = func_0208aca4(gMapPaletteIndexSyncPath);
    gMapControl.a = 1;
    gMapControl.b = 1;
}
