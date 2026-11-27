#include "types.h"

typedef struct { u8 pad[0xa4]; u32 fa4; } G;
typedef struct { G *f0; } H;
extern H gMenuWidgetGridContentFlowObject;
extern u8 gMenuWidgetGridContentFlowLayoutKeyStorage[];
extern s32 ResourceLoad_GetFilePayloadByKey(u32, void *);

s32 MenuWidget_GetGridContentFlowLayoutResource(void)
{
    if (gMenuWidgetGridContentFlowObject.f0 == 0) return 0;
    return ResourceLoad_GetFilePayloadByKey(gMenuWidgetGridContentFlowObject.f0->fa4, gMenuWidgetGridContentFlowLayoutKeyStorage);
}
