#include "types.h"
extern void func_020bcdbc(u32 a);
extern void func_02023118(u32 a);
s32 EventScript_OpReleaseSavedAuxPlaybackNode(u8 *self, u8 *p) {
    func_020bcdbc(p[2]);
    func_02023118(p[2]);
    return 0x10;
}
