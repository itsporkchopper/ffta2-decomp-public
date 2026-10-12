#include "types.h"

typedef struct {
    s32 p0, p4, p8;
    void (*cb)(s32);
} Arg;

extern void func_ov004_02134510(s32);

void func_ov004_0213d064(Arg *arg)
{
    arg->cb(0x10);
    func_ov004_02134510(0x801a);
    arg->cb(0x10);
    func_ov004_02134510(0x801a);
    arg->cb(0x10);
    func_ov004_02134510(0x801a);
    for (;;) {
        arg->cb(1);
    }
}
