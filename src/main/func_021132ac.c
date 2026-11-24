#include "types.h"

extern char abs_0000000c[];
extern void func_02041dd0(s32);
extern void func_02041e10(void);
extern void Scene_RequestChange(s32);
extern void func_ov012_02132fc0(void);

void func_021132ac(u8 *o)
{
    switch (*(s32 *)(o + 8)) {
    case 0:
        *(s32 *)(o + 8) = 3;
        func_02041dd0((s32)abs_0000000c);
        break;
    case 1:
        *(s32 *)(o + 8) = 2;
        func_02041e10();
        Scene_RequestChange(2);
        break;
    default:
        func_ov012_02132fc0();
        break;
    }
}
