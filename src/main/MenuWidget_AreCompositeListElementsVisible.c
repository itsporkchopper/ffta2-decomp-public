#include "types.h"

typedef struct { u32 f0; u32 f4; } H;
extern H gMenuWidgetGridContentFlowObject;

s32 MenuWidget_AreCompositeListElementsVisible(void)
{
    switch (gMenuWidgetGridContentFlowObject.f4) { default: return 0; case 0: return 1; }
}
