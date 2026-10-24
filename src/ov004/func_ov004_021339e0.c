#include "types.h"
typedef struct { u8 pad[0x18]; s32 f18, f1c, f20; } A24;
typedef struct { u8 pad[0x1c]; s32 f1c, f20; u32 f24 : 1; } A28;
typedef struct { A24 a1, a2; A28 a3, a4; u8 pad[0x18]; s32 fb0; } G;
extern G *data_ov004_0213e0c8;
extern G *func_0201f134(u32, s32, u32, s32);
extern void func_02009594(void *, u32, u32);
extern void func_02101bc0(void *, s32, s32);
void func_ov004_021339e0(s32 arg)
{
    A24 *p;
    A28 *q;
    data_ov004_0213e0c8 = func_0201f134(arg, 0xb4, 3, 1);
    func_02009594(data_ov004_0213e0c8, 0, 0xb4);
    data_ov004_0213e0c8->fb0 = -1;
    p = &data_ov004_0213e0c8->a1;
    func_02009594(p, 0, 0x24);
    p->f18 = -1;
    p->f1c = 5;
    p = &data_ov004_0213e0c8->a2;
    func_02009594(p, 0, 0x24);
    p->f1c = -1;
    q = &data_ov004_0213e0c8->a3;
    func_02009594(q, 0, 0x28);
    q->f1c = -1;
    q->f20 = 5;
    data_ov004_0213e0c8->a3.f24 = 1;
    data_ov004_0213e0c8->a3.f20 = arg;
    q = &data_ov004_0213e0c8->a4;
    func_02009594(q, 0, 0x28);
    q->f1c = -1;
    q->f20 = 5;
    data_ov004_0213e0c8->a4.f24 = 1;
    data_ov004_0213e0c8->a4.f20 = arg;
    func_02101bc0(&data_ov004_0213e0c8->a1, 0x50, 2);
    func_02101bc0(&data_ov004_0213e0c8->a2, 0x4f, 2);
    func_02101bc0(&data_ov004_0213e0c8->a3, 0x53, 2);
    func_02101bc0(&data_ov004_0213e0c8->a4, 0x53, 2);
}
