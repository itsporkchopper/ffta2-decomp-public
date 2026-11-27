#include "types.h"

typedef struct {
    u32 f0;
    u32 f4;
    s32 f8;
} B;

extern B data_02132208;

s32 MenuGraphics_IsSubTilemapSceneReady(void)
{
    return data_02132208.f8;
}
