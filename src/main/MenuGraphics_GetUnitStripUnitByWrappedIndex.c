#include "types.h"
extern struct { u8 pad[0x76c]; u8 f76c; } data_02130510;
extern s32 data_02130c04[];
s32 MenuGraphics_GetUnitStripUnitByWrappedIndex(s32 a) {
    return data_02130c04[a % data_02130510.f76c];
}
