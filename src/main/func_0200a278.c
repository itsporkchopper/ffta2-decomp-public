#include "types.h"
extern u32 func_0200a310(u32);
extern u32 func_02009eec(u32);
extern void func_0200a478(void);
void func_0200a278(u32 n) {
    if (func_0200a310(n)) return;
    while (func_02009eec(0) != 0) {}
    if (func_0200a310(n)) return;
    func_0200a478();
    if (func_0200a310(n)) return;
    do {
        func_02009eec(1);
    } while (func_0200a310(n) == 0);
}
