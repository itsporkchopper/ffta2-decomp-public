#include "types.h"

extern s32 data_02131644[];
extern s32 func_020dfd94(void);
extern void UiObj_HideTree(s32 p);

void func_020dfd58(void)
{
    s32 r;

    if (data_02131644[10] == 0) return;
    r = func_020dfd94();
    if (r != 0 && r != 5 && r != 6) goto go;
    return;
go:
    UiObj_HideTree(data_02131644[10]);
}
