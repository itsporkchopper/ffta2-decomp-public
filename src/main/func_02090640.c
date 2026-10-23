#include "types.h"
typedef struct { u8 p0[0x1a]; u16 f1a; } G;
extern G *data_0212eea8;
extern BOOL func_02090140();
extern void func_02090630();
void func_02090640(void)
{
    u8 w, h;
    u32 i, j;
    if (func_02090140(&w, &h) == 0) return;
    j = 0;
    i = 0;
    goto oc;
ob:
    i = 0;
    goto ic;
ib:
    func_02090630(i, j);
    i = (u8)(i + 1);
ic:
    if (i < w) goto ib;
    j = (u8)(j + 1);
oc:
    if (j < h) goto ob;
    data_0212eea8->f1a = 0;
}
