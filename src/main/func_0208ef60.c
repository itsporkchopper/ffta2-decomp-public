#include "types.h"
extern u8 gMapCtrlSyncPath[], gMapDataIndexSyncPath[], gMapTextureIndexSyncPath[], gMapPaletteIndexSyncPath[];
extern void *data_0212eec0, *data_0212eebc, *data_0212eeb8, *data_0212eeb4;
extern struct { void *p; s32 a; s32 b; } data_0212eea8;
extern void *func_0208aca4(void *);
void func_0208ef60(void)
{
    data_0212eec0 = func_0208aca4(gMapCtrlSyncPath);
    data_0212eebc = func_0208aca4(gMapDataIndexSyncPath);
    data_0212eeb8 = func_0208aca4(gMapTextureIndexSyncPath);
    data_0212eeb4 = func_0208aca4(gMapPaletteIndexSyncPath);
    data_0212eea8.a = 1;
    data_0212eea8.b = 1;
}
