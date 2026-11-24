#include "types.h"
typedef struct { u32 pad[5]; void *f14; } G;
extern G data_02131644;
extern void *UiTextPanel_FindById(s32);
extern void func_020dea48(void *, u32);
void UiTextPanel_HideById(s32 a)
{
    void *p;
    if (data_02131644.f14 == 0 || a == -1) return;
    p = UiTextPanel_FindById(a);
    if (p == 0) return;
    func_020dea48(p, 0);
}
