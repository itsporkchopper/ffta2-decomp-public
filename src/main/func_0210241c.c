#include "types.h"
typedef struct { u32 f0; u8 *f4; u32 f8, fc, f10, f14; u8 *f18; s32 f1c; u32 f20; u32 a:1; u32 b:1; u32 c:1; } O;
extern void func_02007b7c(u8 *a, u32 b);
extern void func_02005640(u8 *a, s32 b, u32 c);
extern void func_02005700(u8 *a, s32 b, u32 c);
extern void func_020057c0(u8 *a, s32 b, u32 c);
extern void func_02005880(u8 *a, s32 b, u32 c);
extern void func_02030454(u8 *p);
extern void func_021144c8(u32 a, u8 *p);
extern void func_0208610c(u8 *p);
void func_0210241c(O *o, u32 a)
{
    if (o->f1c != -1) {
        return;
    }
    o->f1c = 0;
    func_02007b7c(o->f18, o->f14);
    switch (a) {
    case 0:
        func_02005640(o->f18, o->f1c, o->f14);
        break;
    case 1:
        func_02005700(o->f18, o->f1c, o->f14);
        break;
    case 2:
        func_020057c0(o->f18, o->f1c, o->f14);
        break;
    case 3:
        func_02005880(o->f18, o->f1c, o->f14);
        break;
    }
    if (o->a) {
        return;
    }
    if (o->b == 1) {
        func_02030454(o->f18);
    } else if (o->c == 1) {
        func_021144c8(4, o->f18);
    } else {
        func_0208610c(o->f18);
    }
    o->f18 = 0;
}
