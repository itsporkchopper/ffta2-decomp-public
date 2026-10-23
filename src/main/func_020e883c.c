#include "types.h"

typedef struct O { u8 pad[0xc]; void (*f0c)(s32); } O;
extern char abs_00000004[];
extern void func_02041dd0(s32 a);
extern void func_ov004_0213d284(void *o);
extern void func_02041e10(void);
extern void func_02093c6c(s32 a);
extern void func_0201f4f8(void);

void func_020e883c(O *o)
{
    func_02041dd0((s32)abs_00000004);
    func_ov004_0213d284(o);
    func_02041e10();
    func_02093c6c(2);
    func_0201f4f8();
    for (;;) {
        o->f0c(1);
    }
}
