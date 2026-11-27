#include "types.h"
typedef struct { s32 f[8]; u16 h20; } G;
extern G gEventResources;
extern void EventScript_ReleaseResources();
extern void func_020bcae0();
extern void func_020d3b50();
void EventScript_ReleaseResourcesAndResetSelection(s32 a)
{
    EventScript_ReleaseResources();
    gEventResources.h20 = 0;
    if (a == 0) return;
    func_020bcae0(0);
    func_020d3b50(0);
}
