#include "types.h"

typedef struct { u32 f0; u32 f4; u8 *f8; } H;
extern H data_02132400;
extern void UiObj_Create(u32, u32, void *, u32);
extern void MenuWidget_HandleGridContentFlowMessage(void);

void MenuWidget_CreateGridContentFlowIfAbsent(void)
{
    if (data_02132400.f0 != 0) return;
    UiObj_Create(0, 0xa8, MenuWidget_HandleGridContentFlowMessage, 0);
}
