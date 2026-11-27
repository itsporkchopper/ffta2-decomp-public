#include "types.h"

typedef struct { u32 f0; u32 f4; } H;
extern H gMenuWidgetGridContentFlowObject;

void MenuWidget_SetCompositeListElementsVisible(s32 a)
{
    u32 v;
    switch (a) { default: v = 0; break; case 0: v = 1; }
    gMenuWidgetGridContentFlowObject.f4 = v;
}
