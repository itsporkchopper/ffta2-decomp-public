#include "types.h"
extern u8 *Battle_GetContext(void);
extern void *func_020fadf0(void *);
extern s32 func_020fad98(void *);
extern void *func_020fadf8(void *);
extern void func_020face4(void *, void *);
void func_0206d63c(s32 a)
{
    s32 t;
    void *p = func_020fadf0(Battle_GetContext() + 0x328 + 0xc400);
    goto cond;
body:
    t = func_020fad98(p);
    if (t == a) {
        func_020face4(Battle_GetContext() + 0x328 + 0xc400, p);
        return;
    }
    p = func_020fadf8(p);
cond:
    if (p != 0) goto body;
}
