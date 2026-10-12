#include "types.h"

typedef struct { u32 a; u32 b; u8 *p; } G;
extern G data_ov004_0213e0c8;

typedef struct { u8 pad[0xa1]; u8 lo : 4; u8 f : 1; } Q;
extern Q *func_020e89a0(void);
extern void func_0201e698(void *, int, int, int, int, int, int);
extern int func_ov004_021343f4(int, int, int);
extern void func_ov004_021343e8(int);
extern void func_020b274c(u32, int);

void func_ov004_02139eac(void *a)
{
    int h1;
    int h2;

    if (func_020e89a0()->f) return;
    func_0201e698(a, 0xac46, 0x20, 0, 0x10, 0, 1);
    h1 = func_ov004_021343f4(0x20, 0x21, 0);
    func_0201e698(a, 0xac47, 0x20, 0, 0x20, 0, 1);
    func_ov004_021343e8(h1);
    h2 = func_ov004_021343f4(0x22, 0x23, 0);
    func_0201e698(a, 0xac48, 0x20, 0, 0x20, 0, 1);
    func_ov004_021343e8(h2);
    func_020b274c(*(u32 *)(data_ov004_0213e0c8.p + 0x38), 1);
    func_0201e698(a, 0xac49, 0x20, 0, 0x20, 0, 1);
    func_020b274c(*(u32 *)(data_ov004_0213e0c8.p + 0x38), 0);
}
