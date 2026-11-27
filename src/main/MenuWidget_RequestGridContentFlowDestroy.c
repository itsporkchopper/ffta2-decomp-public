#include "types.h"

typedef struct { u32 f0; u32 f4; u32 f8; } H;
extern H data_02132400;
extern void UiObj_RequestDestroy(u32);

void MenuWidget_RequestGridContentFlowDestroy(void)
{
    if (data_02132400.f0 == 0) return;
    UiObj_RequestDestroy(data_02132400.f0);
}
