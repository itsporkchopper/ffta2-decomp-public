#include "types.h"
typedef struct {
    u8 pad[0x84];
    s32 f84;
    s32 f88;
} O;
extern O *UiWindow_FindNumericWindowByKind(s32 a);
extern void SaveData_AdjustBoundedIntCounter(s32 a);
void UiWindow_AddNumericWindowValue(s32 a, s32 d)
{
    O *o = UiWindow_FindNumericWindowByKind(a);
    if (o == 0) {
        return;
    }
    if (o->f84 == 0) {
        SaveData_AdjustBoundedIntCounter(d);
    } else {
        o->f88 += d;
    }
}
