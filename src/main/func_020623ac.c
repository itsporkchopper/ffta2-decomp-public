#include "types.h"
extern s32 func_02058200(s32 a);
extern void func_020622f8(u32 o, s32 x);
extern void func_02062270(u32 o);
void func_020623ac(u32 o, s32 a, s32 b, s32 c)
{
    if (b == 0 || func_02058200(a) != 0) {
        func_020622f8(o, c);
        return;
    }
    func_02062270(o);
}
