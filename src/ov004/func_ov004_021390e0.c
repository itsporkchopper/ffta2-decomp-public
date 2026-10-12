#include "types.h"

extern void func_ov004_02136ad8(void);
extern void func_ov004_0213cdc4(void);
extern void func_ov004_02136634(int);
extern void func_ov004_0213acc4(void);
extern void func_ov004_02138f3c(int);
extern void func_ov004_02138cfc(int, int, int);
extern void func_ov004_0213a1e0(int);
extern s8 data_021318a6;

void func_ov004_021390e0(int a, int b, int c)
{
    *(volatile u16 *)0x4000304 |= 0x8000;
    if (b == 0xac21) {
        func_ov004_02136ad8();
        func_ov004_0213cdc4();
        func_ov004_02136634(data_021318a6);
    }
    func_ov004_0213acc4();
    func_ov004_02138f3c(a);
    func_ov004_02138cfc(a, b, c);
    func_ov004_0213a1e0(a);
    *(volatile u16 *)0x4000304 &= ~0x8000;
}
