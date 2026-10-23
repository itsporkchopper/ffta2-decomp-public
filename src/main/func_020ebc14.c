#include "types.h"
typedef struct { u32 f0, f4, f8, fc, f10, f14; } G;
extern G data_021318ec;
extern char data_0211e2d4[], data_0211e2e0[], data_0211e2dc[], data_0211e2d8[];
extern void func_0205361c(void *);
void func_020ebc14(void)
{
    data_021318ec.f10 = 1;
    data_021318ec.fc = 0;
    func_0205361c(data_0211e2d4);
    func_0205361c(data_0211e2e0);
    func_0205361c(data_0211e2dc);
    func_0205361c(data_0211e2d8);
}
