#include "types.h"
typedef struct { s32 f0; s32 f4; s32 f8; s32 fc; u8 a; u8 b; u8 c; u8 d; u8 e[4]; s32 f18; s32 f1c; u8 items[1]; } S;
extern s32 func_020b4e18();
extern void func_020b9e78();
extern s32 func_020b5424();
extern void func_02009650();
extern void func_02009594();
static inline BOOL chk(s32 h) { return (func_020b4e18(h, 8) & 1) != 0; }
void func_020926cc(S *s, s32 h)
{
    func_020b4e18(h, 1);
    func_020b9e78();
    func_02009650(func_020b5424(h, 0x45), s->e, 4);
    s->f18 = 0;
    s->c = func_020b5424(h, 0x2e);
    s->d = func_020b5424(h, 0x2f);
    func_02009594(s->items, 0xff, (s32)(s->a * s->b) * 6);
    s->f18 |= chk(h) ? 2 : 0;
}
