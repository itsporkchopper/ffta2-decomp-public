#include "types.h"

typedef struct {
    u8 pad[0x40];
    u8 f40_0 : 1;
} Obj2;

extern struct { u32 p0; Obj2 *p4; } data_02127cfc;
extern void func_02023188(void *);
extern void func_0201db30(u32, void (*)(void *), u32, u32);
extern void func_020223c0(Obj2 *);

void func_02023200(s32 flag)
{
    if (data_02127cfc.p4 == 0) return;
    if (flag != 0) {
        func_0201db30(5, func_02023188, 0x400, 0xad);
        return;
    }
    data_02127cfc.p4->f40_0 = 0;
    if (data_02127cfc.p0 == 0) return;
    func_020223c0(data_02127cfc.p4);
}
