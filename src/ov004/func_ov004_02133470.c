#include "types.h"
extern void func_ov004_02133440(u8 *a);
extern void SpriteResource_PurgeUnusedGraphics(u8 *a);
extern void SpriteResource_UpdateLoads(u8 *a);
extern void SpriteAnim_UpdateAll(u8 *a);
void func_ov004_02133470(u8 *p) {
    u8 *a = *(u8 **)(p + 8);
    func_ov004_02133440(a);
    SpriteResource_PurgeUnusedGraphics(a);
    SpriteResource_UpdateLoads(a);
    SpriteAnim_UpdateAll(a + 0x1ec + 0x3c00);
}
