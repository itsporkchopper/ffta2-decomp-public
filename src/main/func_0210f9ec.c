#include "types.h"

extern struct { u8 pad[0x94]; u16 h94; u16 h96; } data_02132634;
extern u8 data_0211e880[];
extern u8 data_0211e884[];
extern void Obj_DestroyById(void *p);

void func_0210f9ec(void)
{
    Obj_DestroyById(data_0211e880);
    Obj_DestroyById(data_0211e884);
    data_02132634.h94 = 0;
    data_02132634.h96 = 0;
}
