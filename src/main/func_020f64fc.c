#include "types.h"
typedef struct { u8 pad[0xc]; void (*cb)(s32); } O;
extern char abs_00000005[];
extern void func_02041dd0(s32);
extern s32 func_ov005_021388cc(O *);
extern void func_02041e10(void);
extern s32 func_020917cc(void);
extern void func_02093d0c(s32);
void func_020f64fc(O *o)
{
    s32 t = 1;
w:
    if (func_020917cc() != 1) {
        o->cb(t);
        goto w;
    }
    func_02041dd0((s32)abs_00000005);
    t = func_ov005_021388cc(o);
    func_02041e10();
    func_02093d0c(t);
    t = 1;
    for (;;) {
        o->cb(t);
    }
}
