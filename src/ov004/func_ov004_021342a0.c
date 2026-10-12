#include "types.h"

typedef struct { u32 a; u8 *p; } G;
extern G data_ov004_0213e0c8;
extern void func_02101ea8(void *, int);
extern void func_02102954(void *, int);
extern void func_0201f188(void *);

void func_ov004_021342a0(void)
{
    if (data_ov004_0213e0c8.p == 0) return;
    func_02101ea8(data_ov004_0213e0c8.p + 0x28, 1);
    func_02102954(data_ov004_0213e0c8.p, 1);
    func_0201f188(data_ov004_0213e0c8.p);
    data_ov004_0213e0c8.p = 0;
}
