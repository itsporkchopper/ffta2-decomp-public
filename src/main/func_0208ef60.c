#include "types.h"
extern u8 data_0211ccf8[], data_0211cd0c[], data_0211cd20[], data_0211cd34[];
extern void *data_0212eec0, *data_0212eebc, *data_0212eeb8, *data_0212eeb4;
extern struct { void *p; s32 a; s32 b; } data_0212eea8;
extern void *func_0208aca4(void *);
void func_0208ef60(void)
{
    data_0212eec0 = func_0208aca4(data_0211ccf8);
    data_0212eebc = func_0208aca4(data_0211cd0c);
    data_0212eeb8 = func_0208aca4(data_0211cd20);
    data_0212eeb4 = func_0208aca4(data_0211cd34);
    data_0212eea8.a = 1;
    data_0212eea8.b = 1;
}
