#include "types.h"
extern void func_0208a3f0(void);
extern void NameEntry_StartWithOverlay(s32 a);
extern void NameEntry_PollAndReleaseOverlay(void);
extern void func_0208a3ec(void);
s32 EventScript_OpStartNameEntry(u8 *context, u8 *cmd) {
    func_0208a3f0();
    NameEntry_StartWithOverlay(cmd[2]);
    *(void **)(context + 0x1c) = (void *)NameEntry_PollAndReleaseOverlay;
    *(void **)(context + 8) = (void *)func_0208a3ec;
    return 0x15;
}
