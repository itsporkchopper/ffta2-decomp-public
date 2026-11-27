#include "types.h"
extern struct { u8 pad[0x14]; s32 f14; } data_02130174;
extern void func_020a6b64(s32);
extern void func_020a6bd4(void);
extern void SubOam_ClearRange(s32, s32);
extern void MenuGraphics_QueueSubOam(void);
extern void MenuGraphics_ReleaseSharedSubResources(void);
void func_020ab8f0(void) {
    data_02130174.f14 = 8;
    func_020a6b64(0);
    func_020a6bd4();
    SubOam_ClearRange(0, -1);
    MenuGraphics_QueueSubOam();
    MenuGraphics_ReleaseSharedSubResources();
}
