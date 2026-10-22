#include "types.h"
#pragma opt_common_subs off
#pragma opt_propagation off

typedef struct { u8 b[0x14]; } T;

typedef struct O {
    u32 f0;
    u8 *f4;
    u32 f8;
    u32 fc;
    void (**f10)(void);
    void (**f14)(void);
    u8 pad18[4];
    u32 low : 24;
    u32 hi : 8;
} O;

extern T data_0211e8d4[];
extern u32 func_0200c820(O *);
extern BOOL func_0200cb24(T *, u8 *, u32);
extern void func_02009594(u8 *, u32, u32);
extern void func_02008e98(void);
extern void func_02000970(u8 *);
extern void func_02007b7c(u8 *, u32);

void FS_StartOverlay(O *o)
{
    u32 n = func_0200c820(o);
    void (**p)(void);
    void (**e)(void);

    if (*(u16 *)0x027ffc40 == 2) {
        BOOL ok = 0;
        if (o->hi & 2) {
            T *t = data_0211e8d4;
            T *s = data_0211e8d4;
            s32 cnt = t - s;
            if (o->f0 < cnt) {
                ok = func_0200cb24(&s[o->f0], o->f4, n);
            }
        }
        if (!ok) {
            func_02009594(o->f4, 0, n);
            func_02008e98();
            return;
        }
    }
    if (o->hi & 1) {
        func_02000970(o->f4 + n);
    }
    func_02007b7c(o->f4, o->f8);
    p = o->f10;
    e = o->f14;
    for (; p < e; p++) {
        if (*p != 0) {
            (*p)();
        }
    }
}
