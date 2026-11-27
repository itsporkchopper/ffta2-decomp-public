#include "types.h"

extern void Obj_ShowMessageAndWaitForClose(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g);

void SaveMenu_ShowMessageAndWait(u32 a, u32 b)
{
    Obj_ShowMessageAndWaitForClose(a, b, 0x40, 0, 8, 0, 0);
}
