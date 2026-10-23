#include "types.h"
extern u8 *func_020672ec(void);
extern BOOL func_0206f084(void);
extern s32 func_020643e8(void *p);
extern void func_0201dd24(s32 a);
extern u32 data_02129a8c;
typedef struct { u8 pad[0xc]; void (*cb)(s32); } M;
void func_0206f948(M *m)
{
    s32 r;
    for (;;) {
        m->cb(1);
        if (func_0206f084() == 0) continue;
        if (*(s32 *)(func_020672ec() + 0x3dd0) != 0) continue;
        if (*(s32 *)(func_020672ec() + 0x3dd0) != 0) continue;
        if (func_020672ec() == 0) r = 1;
        else r = func_020643e8(func_020672ec() + 0x9db8);
        if (r != 0) break;
    }
    func_0201dd24(0xa8);
    func_0201dd24(0xa9);
    func_0201dd24(0xaa);
    func_0201dd24(0xab);
    data_02129a8c = 0;
}
