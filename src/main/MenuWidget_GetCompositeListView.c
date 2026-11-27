#include "types.h"

typedef struct { u8 pad[8]; u8 f8; u8 f9; } G;
typedef struct { u32 f0; u32 f4; G *f8; } H;
extern H gMenuWidgetGridContentFlowObject;

u32 MenuWidget_GetCompositeListView(s32 a)
{
    if (gMenuWidgetGridContentFlowObject.f0 == 0) return 0;
    switch (a) {
    case 2: return gMenuWidgetGridContentFlowObject.f8->f8;
    case 5: return gMenuWidgetGridContentFlowObject.f8->f9;
    default: return 0;
    }
}
