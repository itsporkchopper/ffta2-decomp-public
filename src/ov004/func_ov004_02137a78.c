#include "types.h"

typedef struct { u32 a; u32 b; u8 *p; } G;
extern G data_ov004_0213e0c8;
extern int func_020e8b6c(void);
extern void func_ov004_02137980(int, int);

#define SLOT(i) (*(s32 *)(data_ov004_0213e0c8.p + (i) * 4 + 0x68))

typedef struct { u8 pad[10]; u16 f[5]; } S;
#define INC(n) S_->f[n] += 1; if (S_->f[n] > 0x3e7) S_->f[n] = 0x3e7

#pragma opt_strength_reduction off
void func_ov004_02137a78(S *S_)
{
    int i;
    i = 0;
    goto cond;
body:
    func_ov004_02137980(i, (s8)SLOT(i));
    if (i == 0) {
        switch (SLOT(i)) {
        case 0: INC(0); break;
        case 1: INC(1); break;
        case 2: INC(2); break;
        case 3: INC(3); break;
        case 4:
        case 5: INC(4); break;
        }
    }
    SLOT(i) = 5;
    i++;
cond:
    if (i < func_020e8b6c()) goto body;
}
