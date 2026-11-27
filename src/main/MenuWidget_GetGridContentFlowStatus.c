#include "types.h"

typedef struct { u8 pad[0x7c]; u8 f7c; u8 f7d; } G;
typedef struct { G *f0; u32 f4; G *f8; } H;
extern H gMenuWidgetGridContentFlowObject;

u32 MenuWidget_GetGridContentFlowStatus(void)
{
    G *g = gMenuWidgetGridContentFlowObject.f0;
    if (g == 0) return 0;
    if (g->f7c != 0x17) return 4;
    return g->f7d;
}
