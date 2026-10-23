#include "types.h"
typedef struct { u8 p[2]; u16 h2; u8 b4; } S;
extern s32 func_020d0bf8(u32);
extern void func_020d0c20(u32, s32);
extern S *func_020cb308(u32);
extern void func_020d0c78(u32, u32);
void func_020f5ee4(u32 x)
{
    u32 id;
    S *s;
    if (x >= 0x80) {
        return;
    }
    id = (u16)(x + 0x184);
    if (func_020d0bf8(id) != 0) {
        return;
    }
    func_020d0c20(id, 1);
    s = func_020cb308(x);
    if (s->h2 == 0) {
        return;
    }
    func_020d0c78(s->h2, s->b4);
}
