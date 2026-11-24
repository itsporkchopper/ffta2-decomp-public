#include "types.h"
typedef struct { u8 pad[0x3a]; vu16 f3a; } T;
extern T gTouchPanelSdkState;
void func_0200dff0(u32 m)
{
    while (gTouchPanelSdkState.f3a & m) {}
}
