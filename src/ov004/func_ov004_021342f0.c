#include "types.h"

typedef struct { u32 a; u8 *p; } G;
extern G gAuction;
typedef struct { u8 pad[0xa1]; u8 lo : 4; u8 f : 1; } F;
typedef struct { u8 pad[0xc]; void (*cb)(int); } C;
extern F *func_020e89a0(void);
extern int func_021026a4(void *);
extern int MenuGraphics_FinishResourceLoad(void *);
extern void func_0210285c(void *);
extern void func_02101d1c(void *);
extern int func_02102900(void *);
extern int func_02101e54(void *);

void func_ov004_021342f0(C *c)
{
    if (func_020e89a0()->f) return;
    {
        int one = 1;
        for (;;) {
            if (func_021026a4(gAuction.p) && MenuGraphics_FinishResourceLoad(gAuction.p + 0x28)) break;
            c->cb(one);
        }
    }
    func_0210285c(gAuction.p);
    func_02101d1c(gAuction.p + 0x28);
    {
        int one = 1;
        for (;;) {
            if (func_02102900(gAuction.p) && func_02101e54(gAuction.p + 0x28)) break;
            c->cb(one);
        }
    }
}
