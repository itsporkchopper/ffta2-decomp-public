#include "types.h"

typedef struct {
    u32 pad0[3];
    void *a;
    u32 pad1;
    u32 na;
    void *b;
    u32 pad2;
    u32 nb;
} Ctx;

extern Ctx *data_027e1070;
extern void func_020110d0(void *base, u32 n, u32 size, void *cmp, void *buf);
extern s32 func_ov000_01ffad20(s32 *a, s32 *b);
extern s32 func_ov000_01ffad30(s32 *a, s32 *b);

void func_ov000_01ffad40(void) {
    u8 buf[0x40];
    func_020110d0(data_027e1070->a, data_027e1070->na, 0xc, func_ov000_01ffad20, buf);
    func_020110d0(data_027e1070->b, data_027e1070->nb, 0x10, func_ov000_01ffad30, buf);
}
