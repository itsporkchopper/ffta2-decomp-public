#include "types.h"
extern void func_02113c6c(void);
extern void func_02113c70(void);
extern void func_0200ea4c(void *a);
extern void func_0200ea7c(void *a);
extern char data_02132e68[];
extern char data_02132e74[];
extern struct { u32 a, b, c, d, e, f, g, h; } data_02132e60;
void func_02113d2c(void)
{
    data_02132e60.c = (u32)func_02113c6c;
    data_02132e60.d = 0;
    func_0200ea4c(data_02132e68);
    data_02132e60.f = (u32)func_02113c70;
    data_02132e60.g = 0;
    func_0200ea7c(data_02132e74);
    data_02132e60.a = 1;
}
