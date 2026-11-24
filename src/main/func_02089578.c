#include "types.h"
extern char abs_0000000e[];

extern void Overlay_LoadSlot(s32);
extern void SaveWrite_Main(s32);
extern void Overlay_UnloadCurrent(void);

void func_02089578(s32 a)
{
    Overlay_LoadSlot((s32)abs_0000000e);
    SaveWrite_Main(a);
    Overlay_UnloadCurrent();
}
