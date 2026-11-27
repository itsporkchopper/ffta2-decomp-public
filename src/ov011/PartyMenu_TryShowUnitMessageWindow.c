#include "types.h"

typedef struct {
    u8 b0;
    u8 b1;
    u8 b2;
    u8 pad[5];
} S;

extern void MI_CpuFill8(void *, s32, s32);
extern s32 UiWindow_TryShowUnitMessageWindow(s32, u32, void *);

s32 PartyMenu_TryShowUnitMessageWindow(u32 a) {
    S s;
    MI_CpuFill8(&s, 0, 8);
    s.b2 = 2;
    return UiWindow_TryShowUnitMessageWindow(0, a, &s);
}
