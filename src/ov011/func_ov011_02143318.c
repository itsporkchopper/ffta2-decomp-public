#include "types.h"

extern s32 func_02089448(void);
extern void *func_0201db30(s32, void *, s32, s32);
extern void func_02089438(void);
extern void func_ov011_0214278c(void);

void func_ov011_02143318(void) {
    u32 *p;
    if (func_02089448() != 0) return;
    p = func_0201db30(0, func_ov011_0214278c, 0, 0xb0);
    p[2] = 0;
    func_02089438();
}
