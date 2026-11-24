#include "types.h"

extern s32 Unit_GetProperty(s32 o, s32 n);
extern s32 func_020b82a0(s32 a, s32 b);
extern s32 func_020b82c8(s32 a, s32 b);
extern u8 *Unit_GetAbilityProgressPointer(s32 a, s32 id, s32 x, s32 t, u32 *w, s32 z, s32 one);

void func_020b82fc(s32 a, s32 b, s32 id, s32 kind, s32 e)
{
    u32 w = 0;
    u8 *res = 0;
    s32 x;

    if (id == 0) {
        return;
    }
    if (kind == 0 && id >= 1 && id <= 0x335) {
        if (b & 0xf000) {
            x = func_020b82c8(id, b & 0xff);
        } else {
            x = func_020b82a0(id, Unit_GetProperty(a, b) & 0xff);
        }
        res = Unit_GetAbilityProgressPointer(a, id, x, Unit_GetProperty(a, 6) & 0xff, &w, 0, 1);
    } else if (kind == 1 && id >= 0x336 && id <= 0x352) {
        res = Unit_GetAbilityProgressPointer(a, id, 0, Unit_GetProperty(a, 6) & 0xff, &w, 0, 1);
    } else if (kind == 2 && id >= 0x353 && id <= 0x37a) {
        res = Unit_GetAbilityProgressPointer(a, id, 0, Unit_GetProperty(a, 6) & 0xff, &w, 0, 1);
    }
    if (res == 0) {
        return;
    }
    if (e != 0) {
        *res = w | 0x80;
    } else {
        *res = 0;
    }
}
