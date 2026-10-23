#include "types.h"
typedef struct {
    u8 pad0[4]; u8 f4; u8 pad5[5]; u16 fa; u8 pad_c[0x28 - 0xc];
    u8 f28[0xc]; u16 f34; u16 f36; u16 f38;
} O;
extern O *func_020bd280(void);
extern u32 func_020b4e18(O *o, u32 m);
extern void func_02009594(void *, u32, u32);
static inline BOOL z(O *o) {
    return func_020b4e18(o, 6) == 0;
}
static inline BOOL has(O *o, u32 m) {
    return (func_020b4e18(o, 8) & m) != 0;
}
void func_020bc9d0(void) {
    O *o = func_020bd280();
    s32 i = 0;
    goto cond;
body:
    if (z(o)) goto next;
    if (!has(o, 0x800)) goto next;
    o->fa &= ~0x800;
    o->f4 = 0;
    o->f34 = o->f36;
    o->f38 = 0;
    func_02009594(o->f28, 0, 0xc);
next:
    i++;
    o = (O *)((u8 *)o + 0x11c);
cond:
    if (i < 0x18) goto body;
}
