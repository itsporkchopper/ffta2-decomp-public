#include "types.h"
extern void func_0200ab20(void);
extern void func_0200ac2c(u32, void *);
extern void func_0201065c(void);
extern struct { u32 f0; u32 f4; } data_02121380;
void func_02010630(void) {
    func_0200ab20();
    func_0200ac2c(0xe, (void *)func_0201065c);
    data_02121380.f4 = 0;
}
