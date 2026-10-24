#include "types.h"

typedef struct {
    u8 pad0[0x1c];
    u32 f1c;
    u32 f20;
} T;

typedef struct {
    u16 a;
    u8 pad[6];
} F;

typedef struct {
    u32 p;
    u32 pad;
} E;

extern T data_02120a0c;
extern volatile F data_02120a4c[];
extern volatile E data_02120a50[];
extern s32 func_0200e008(void);
extern void func_0200e610(u32);

u32 func_0200e32c(u32 a, u32 b, u32 c, u32 d)
{
    u32 x;
    if (func_0200e008() == 0) {
        return 1;
    }
    x = (a & 0xff) | 0x6500;
    data_02120a0c.f1c = c;
    data_02120a0c.f20 = d;
    data_02120a4c[a].a = 0;
    data_02120a50[a].p = b;
    func_0200e610(x | 0x3000000);
    return 0;
}
