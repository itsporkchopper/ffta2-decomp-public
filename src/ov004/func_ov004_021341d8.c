#include "types.h"
typedef struct { u8 pad[0xa1]; u8 f : 4; u8 bit : 1; u8 rest : 3; } Cfg;
typedef struct { u32 a; u8 *p; } G;
extern G data_ov004_0213e0c8;
extern Cfg *func_020e89a0(void);
extern u8 *func_0201f134(u32 a, u32 b, u32 c, u32 d);
extern void func_02009594(void *p, u32 v, u32 n);
extern void func_02101bc0(void *p, u32 a, u32 b);
void func_ov004_021341d8(u32 arg) {
    u8 *t;
    if (func_020e89a0()->bit != 0) return;
    data_ov004_0213e0c8.p = func_0201f134(arg, 0x6c, 3, 1);
    func_02009594(data_ov004_0213e0c8.p, 0, 0x6c);
    t = data_ov004_0213e0c8.p;
    func_02009594(t, 0, 0x28);
    *(s32 *)(t + 0x1c) = -1;
    *(s32 *)(t + 0x20) = 5;
    func_02101bc0(data_ov004_0213e0c8.p, 0x52, 2);
    t = data_ov004_0213e0c8.p;
    func_02009594(t + 0x28, 0, 0x24);
    *(s32 *)(t + 0x40) = -1;
    *(s32 *)(t + 0x44) = 5;
    func_02101bc0(data_ov004_0213e0c8.p + 0x28, 0x51, 2);
}
