#include "types.h"

typedef struct {
    u32 a, b;
} E;
extern s32 data_02126028[];

extern E *Mem_GetHeapEntry(u32 n);
extern u32 func_0204d764(void);
extern u32 func_02007dc0(u32 a);
extern u32 func_02007dac(u32 a);
extern u32 func_02008118(u32 a, u32 b, u32 c, u32 d);
extern void OS_SetArenaLo(u32 a, u32 b);
extern u32 func_020081c0(u32 a, u32 b, u32 c);
extern void func_020080e8(u32 a, u32 b);
extern s32 func_02008258(u32 a, u32 b);
extern u32 func_02007fe0(u32 a, u32 b, u32 c);
extern u32 func_0201aec4(u32 a, u32 b, u32 c);
extern void func_0201afec(u32 a, u32 b);

void func_0201eed8(u32 a, u32 b, s32 c, u32 d)
{
    s32 *tab = data_02126028;
    E *e = Mem_GetHeapEntry(b);
    if (e == 0) {
        return;
    }
    e->b = 0;
    if (a == 0) {
        u32 r = func_0204d764();
        tab[a] = 0;
        e->a = r + d;
    } else {
        if (tab[a] < 0) {
            u32 x = func_02007dc0(a);
            u32 y = func_02007dac(a);
            u32 z = func_02008118(a, x, y, d);
            OS_SetArenaLo(a, z);
            if (a == 3) {
                return;
            }
            x = func_02007dc0(a);
            y = func_02007dac(a);
            tab[a] = func_020081c0(a, x, y);
            func_020080e8(a, tab[a]);
        }
        if (c < 0) {
            c = func_02008258(a, tab[a]);
        }
        e->a = func_02007fe0(a, tab[a], c);
    }
    e->b = func_0201aec4(e->a, c, 2);
    func_0201afec(e->b, 1);
}
