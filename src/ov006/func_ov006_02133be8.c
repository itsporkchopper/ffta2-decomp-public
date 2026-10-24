#include "types.h"

typedef struct A24 {
    u8 pad0[0x18];
    s32 f18;
    s32 f1c;
    s32 f20;
} A24;
typedef struct A28 {
    u8 pad0[0x1c];
    s32 f1c;
    s32 f20;
    u32 f24 : 1;
} A28;
typedef struct G {
    u8 pad0[0x448];
    A24 a1;
    A24 a2;
    A28 a3;
    A28 a4;
    A28 a5;
    A28 a6;
} G;

extern G *data_ov006_02136200;
extern void func_02009594(void *, u32, u32);
extern void func_02101bc0(void *, s32, s32);

void func_ov006_02133be8(s32 a)
{
    A24 *p;
    A28 *q;
    p = &data_ov006_02136200->a1;
    func_02009594(p, 0, 0x24);
    p->f18 = -1;
    p->f1c = 5;
    p = &data_ov006_02136200->a2;
    func_02009594(p, 0, 0x24);
    p->f1c = -1;
    q = &data_ov006_02136200->a3;
    func_02009594(q, 0, 0x28);
    q->f1c = -1;
    q->f20 = 5;
    data_ov006_02136200->a3.f24 = 1;
    data_ov006_02136200->a3.f20 = a;
    q = &data_ov006_02136200->a4;
    func_02009594(q, 0, 0x28);
    q->f1c = -1;
    q->f20 = 5;
    data_ov006_02136200->a4.f24 = 1;
    data_ov006_02136200->a4.f20 = a;
    q = &data_ov006_02136200->a5;
    func_02009594(q, 0, 0x28);
    q->f1c = -1;
    q->f20 = 5;
    data_ov006_02136200->a5.f24 = 1;
    data_ov006_02136200->a5.f20 = a;
    q = &data_ov006_02136200->a6;
    func_02009594(q, 0, 0x28);
    q->f1c = -1;
    q->f20 = 5;
    data_ov006_02136200->a6.f24 = 1;
    data_ov006_02136200->a6.f20 = a;
    func_02101bc0(&data_ov006_02136200->a1, 0x50, 2);
    func_02101bc0(&data_ov006_02136200->a2, 0x4f, 2);
    func_02101bc0(&data_ov006_02136200->a3, 0x54, 2);
    func_02101bc0(&data_ov006_02136200->a4, 0x55, 2);
    func_02101bc0(&data_ov006_02136200->a5, 0x56, 2);
    func_02101bc0(&data_ov006_02136200->a6, 0x53, 2);
}
