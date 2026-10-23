#include "types.h"
typedef struct { u8 pad[0xc]; void (*cb)(s32); } O;
extern char abs_0000000d[];
extern s8 data_02129a68[];
extern s32 func_020917cc(void);
extern void func_020917dc(s32 v);
extern void func_02041dd0(s32 v);
extern s32 func_ov013_021348bc(O *o);
extern void func_02041e10(void);
void func_020574dc(O *o)
{
    s32 one;
    data_02129a68[3] = 0;
    data_02129a68[0] = 1;
    data_02129a68[2] = 0;
    one = 1;
    for (;;) {
        if (func_020917cc() == 1) break;
        o->cb(one);
    }
    func_020917dc(2);
    func_02041dd0((s32)abs_0000000d);
    data_02129a68[2] = func_ov013_021348bc(o);
    data_02129a68[0] = 0;
    func_02041e10();
    for (;;) {
        one = 1;
        o->cb(one);
    }
}
