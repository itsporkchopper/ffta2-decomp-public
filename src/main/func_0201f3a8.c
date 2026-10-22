#include "types.h"

extern void func_0201f1d4(void);
extern void func_020da84c(void);
extern void func_02088db0(void);
extern void func_0208a94c(void);
extern void func_021132ac(void);
extern void func_021146e4(void);
extern void func_020cab40(void);
extern void func_020e883c(void);
extern void func_020f64b0(void);
extern void func_0210cf24(void);
extern void func_021129c8(void);
extern void func_0201f1f4(void);
extern void func_0201f1e4(void);
extern void func_0201f1d8(void);
extern void func_021011b8(void);
extern void func_0201e4dc(void);

extern void func_0201f384(u32 n, void (*f)(void), u32 b);
extern void func_0201db30(u32 a, void (*f)(void), u32 b, u32 c);

void func_0201f3a8(void)
{
    func_0201f384(0, func_0201f1d4, 0);
    func_0201f384(1, func_020da84c, 0);
    func_0201f384(2, func_02088db0, 0);
    func_0201f384(3, func_0208a94c, 0);
    func_0201f384(7, func_021132ac, 0);
    func_0201f384(10, func_021146e4, 0);
    func_0201f384(4, func_020cab40, 0x2000);
    func_0201f384(5, func_020e883c, 0x2000);
    func_0201f384(6, func_020f64b0, 0x2000);
    func_0201f384(8, func_0210cf24, 0x2000);
    func_0201f384(9, func_021129c8, 0x2000);
    func_0201e4dc();
    func_0201db30(0, func_0201f1f4, 0, 1);
    func_0201db30(0, func_0201f1e4, 0, 0x401);
    func_0201db30(0, func_0201f1d8, 0, 0x403);
    func_0201db30(0, func_021011b8, 0x1000, 0xa4);
}
