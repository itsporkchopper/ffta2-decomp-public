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

typedef struct W24 { u8 pad[0x400]; A24 a; } W24;
typedef struct W28 { u8 pad[0x400]; A28 a; } W28;

extern G *data_ov006_02136200;
extern void func_02009594(void *, u32, u32);
extern void func_02101bc0(void *, s32, s32);

void func_ov006_02133be8(s32 a)
{
    u8 *r;
    r = (u8 *)data_ov006_02136200 + 0x48;
    func_02009594(&((W24 *)r)->a, 0, 0x24);
    ((W24 *)r)->a.f18 = -1;
    ((W24 *)r)->a.f1c = 5;
    r = (u8 *)data_ov006_02136200 + 0x6c;
    func_02009594(&((W24 *)r)->a, 0, 0x24);
    ((W24 *)r)->a.f1c = -1;
    r = (u8 *)data_ov006_02136200;
    func_02009594(&((G *)r)->a3, 0, 0x28);
    ((G *)r)->a3.f1c = -1;
    ((G *)r)->a3.f20 = 5;
    r = (u8 *)data_ov006_02136200;
    ((G *)r)->a3.f24 = 1;
    data_ov006_02136200->a3.f20 = a;
    r = (u8 *)data_ov006_02136200 + 0xb8;
    func_02009594(&((W28 *)r)->a, 0, 0x28);
    ((W28 *)r)->a.f1c = -1;
    ((W28 *)r)->a.f20 = 5;
    r = (u8 *)data_ov006_02136200;
    ((G *)r)->a4.f24 = 1;
    data_ov006_02136200->a4.f20 = a;
    r = (u8 *)data_ov006_02136200;
    func_02009594(&((G *)r)->a5, 0, 0x28);
    ((G *)r)->a5.f1c = -1;
    ((G *)r)->a5.f20 = 5;
    r = (u8 *)data_ov006_02136200;
    ((G *)r)->a5.f24 = 1;
    data_ov006_02136200->a5.f20 = a;
    r = (u8 *)data_ov006_02136200 + 0x108;
    func_02009594(&((W28 *)r)->a, 0, 0x28);
    ((W28 *)r)->a.f1c = -1;
    ((W28 *)r)->a.f20 = 5;
    r = (u8 *)data_ov006_02136200;
    ((G *)r)->a6.f24 = 1;
    data_ov006_02136200->a6.f20 = a;
    func_02101bc0(&data_ov006_02136200->a1, 0x50, 2);
    func_02101bc0(&data_ov006_02136200->a2, 0x4f, 2);
    func_02101bc0(&data_ov006_02136200->a3, 0x54, 2);
    func_02101bc0(&data_ov006_02136200->a4, 0x55, 2);
    func_02101bc0(&data_ov006_02136200->a5, 0x56, 2);
    func_02101bc0(&data_ov006_02136200->a6, 0x53, 2);
}
