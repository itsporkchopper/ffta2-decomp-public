#include "types.h"
extern u32 data_0211ed48;
extern u32 data_0211ed4c;
extern void func_0200795c(void *);
extern void func_02009e18(void);
extern void func_0200a528(void);
void func_02009db8(void) {
    if (data_0211ed48 != 0) return;
    data_0211ed48 = 1;
    func_0200795c(&data_0211ed4c);
    func_02009e18();
    func_0200a528();
}
