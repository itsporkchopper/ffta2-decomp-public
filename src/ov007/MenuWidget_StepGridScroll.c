#include "types.h"

extern s32 LineStepper_IsDone(u8 *p);
extern void LineStepper_Step(u8 *p);
extern void func_ov007_021409f0(u8 *p, s32 a, s32 b);
extern BOOL func_ov007_02140b24(u8 *p);
extern void func_ov007_0214018c(u32 o, s32 v);

void MenuWidget_StepGridScroll(u8 *p)
{
    s32 r = 0;
    if (LineStepper_IsDone(p + 0x6d8) == 0) {
        LineStepper_Step(p + 0x6d8);
        r = 1;
    }
    if (LineStepper_IsDone(p + 0x6ee) == 0) {
        LineStepper_Step(p + 0x6ee);
        r = 1;
    }
    if (r == 0) {
        if (p[0x85] != 0) {
            p[0x85]--;
        }
    }
    func_ov007_021409f0(p, *(s16 *)(p + 0x6d8), *(s16 *)(p + 0x6ee));
    if (*(u32 *)(p + 0x720) != 0) {
        func_ov007_0214018c(*(u32 *)(p + 0x720), func_ov007_02140b24(p));
    }
}
