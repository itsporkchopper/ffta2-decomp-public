#include "types.h"
extern struct { u32 p; u32 f4; u32 f8; } data_02131b60;
void MenuWidget_SetTextContentListGate(u32 v)
{
    data_02131b60.f4 = v;
}
