#include "types.h"
extern struct { u8 pad[0x28]; s32 f28; } data_02130174;
extern s32 MenuGraphics_PollShutdownAfterFade(void);
extern void func_020ebd50(s32);
extern void func_0210137c(void);
s32 func_020ab878(void) {
    if (MenuGraphics_PollShutdownAfterFade() == 0) {
        return 0;
    }
    func_020ebd50(1);
    func_0210137c();
    data_02130174.f28 = 0;
    return 1;
}
