#include "types.h"
typedef struct { u8 n; u8 pad[3]; u8 *p; } E;
typedef struct { u32 f0; u8 *f4; u32 f8; E *fc; u32 f10, f14; u8 *f18; s32 f1c; u32 f20; u32 f24; } O;
extern s32 func_020a1768(u32 a, u32 b);
extern void func_02007b7c(u8 *a, u32 b);
extern void func_02005588(u8 *a, s32 b, u32 c);
extern void func_0208610c(u8 *p);
void func_0210289c(O *o)
{
    if (o->f1c != -1) {
        return;
    }
    o->f1c = func_020a1768(10, o->f14);
    func_02007b7c(o->f18, o->f14);
    func_02005588(o->f18, o->f1c, o->f14);
    if (o->f24 & 1) {
        return;
    }
    func_0208610c(o->f18);
    o->f18 = 0;
}
