#include "types.h"
extern u8 *UiWindow_FindNumericWindowByKind(s32 a);
extern void func_020e39fc(u8 *o, s32 a, s32 b, u32 c);
void UiWindow_SetNumericWindowImageColors(s32 a, s32 b, s32 c, u32 d)
{
    u8 *o = UiWindow_FindNumericWindowByKind(a);
    if (o == 0) {
        return;
    }
    func_020e39fc(o, b, c, d);
}
