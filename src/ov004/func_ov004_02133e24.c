#include "types.h"
extern u8 *gAuction;
extern void Obj_DestroyById(void *p);
extern s32 func_020e8b6c(void);
extern void func_02101f00(u8 *p, u32 a);
extern void func_0210221c(u8 *p, u32 a, u32 b);
extern void func_021025a8(u8 *p, u32 a, u32 b);
extern void Mem_Free(u8 *p);
#pragma opt_strength_reduction off
void func_ov004_02133e24(void) {
    s32 i = 0;
    goto cond;
body:
    Obj_DestroyById(gAuction + 0x98 + i * 4);
    i++;
cond:
    if (i < func_020e8b6c()) goto body;
    if (*(s32 *)(gAuction + 0xb0) != -1) {
        Obj_DestroyById(gAuction + 0xb0);
    }
    func_02101f00(gAuction, 1);
    func_0210221c(gAuction + 0x24, 0, 1);
    func_021025a8(gAuction + 0x48, 0, 1);
    func_021025a8(gAuction + 0x70, 2, 1);
    Mem_Free(gAuction);
    gAuction = 0;
}
