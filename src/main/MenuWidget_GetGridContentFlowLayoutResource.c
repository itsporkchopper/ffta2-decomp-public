#include "types.h"

typedef struct { u8 pad[0xa4]; u32 fa4; } G;
typedef struct { G *f0; } H;
extern H data_02132400;
extern u8 data_0211e818[];
extern s32 ResourceLoad_GetFilePayloadByKey(u32, void *);

s32 MenuWidget_GetGridContentFlowLayoutResource(void)
{
    if (data_02132400.f0 == 0) return 0;
    return ResourceLoad_GetFilePayloadByKey(data_02132400.f0->fa4, data_0211e818);
}
