#include "types.h"

extern u8 *data_ov004_0213e0c8;
extern void func_02102670(void *, int);

void func_ov004_02139164(void)
{
    func_02102670(data_ov004_0213e0c8 + 0x48, 0);
    func_02102670(data_ov004_0213e0c8 + 0x70, 2);
}
