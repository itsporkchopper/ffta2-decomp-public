#include "types.h"

typedef struct { u32 a; u32 b; u8 *p; } G;
extern G data_ov004_0213e0c8;
extern void func_020d0c50(int);
extern void func_020e89b4(void);
extern void func_020e89a0(void);
extern int func_020e8b6c(void);
extern void func_020d0c20(int, int);
extern int func_020d0bf8(int);

#define K(i) (*(s8 *)(data_ov004_0213e0c8.p + (i) * 0x118 + 0x127))

#pragma opt_strength_reduction off
void func_ov004_02139198(void)
{
    int i;
    func_020d0c50(0x16);
    func_020e89b4();
    func_020e89a0();
    i = 1;
    goto cond;
body:
    if (K(i) == 0xf) func_020d0c20(0x6e0, 1);
    if (K(i) == 0x16) {
        func_020d0c20(0x6e1, 1);
        func_020d0c20(0x6e1 + 0xba, 1);
    }
    if (K(i) == 0xb) func_020d0c20(0x6e1 - 0x14, 1);
    if (K(i) == 0x1f) func_020d0c20(0x6e1 - 0x13, 1);
    if (!func_020d0bf8(0x4ca) && K(i) == 0x1d) func_020d0c20(0x6e1 - 0x15, 1);
    i++;
cond:
    if (i < func_020e8b6c()) goto body;
}
