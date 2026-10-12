#include "types.h"
typedef struct {
    u8 p0[0x18];
    s32 f18;
    s32 f1c;
    u8 p1[0x40 - 0x20];
    s32 f40;
    u8 p2[0x64 - 0x44];
    s32 f64;
    s32 f68;
    u32 f6c : 1;
    u8 p3[0x8c - 0x70];
    s32 f8c;
    s32 f90;
    u32 f94 : 1;
    u8 p4[0xb0 - 0x98];
    s32 fb0;
} T;
extern T *data_ov004_0213e0c8;
extern T *func_0201f134(u32 a, u32 b, u32 c, u32 d);
extern void func_02009594(void *p, u32 v, u32 n);
extern void func_02101bc0(void *p, u32 a, u32 b);
void func_ov004_021339e0(s32 arg) {
    T *t;
    data_ov004_0213e0c8 = func_0201f134(arg, 0xb4, 3, 1);
    func_02009594(data_ov004_0213e0c8, 0, 0xb4);
    data_ov004_0213e0c8->fb0 = -1;
    t = data_ov004_0213e0c8;
    func_02009594(t, 0, 0x24);
    t->f18 = -1;
    t->f1c = 5;
    t = data_ov004_0213e0c8;
    func_02009594((u8 *)t + 0x24, 0, 0x24);
    t->f40 = -1;
    t = data_ov004_0213e0c8;
    func_02009594((u8 *)t + 0x48, 0, 0x28);
    t->f64 = -1;
    t->f68 = 5;
    { T *u = data_ov004_0213e0c8; u->f6c = 1; data_ov004_0213e0c8->f68 = arg; t = u; }
    t = data_ov004_0213e0c8;
    func_02009594((u8 *)t + 0x70, 0, 0x28);
    t->f8c = -1;
    t->f90 = 5;
    data_ov004_0213e0c8->f94 = 1;
    data_ov004_0213e0c8->f90 = arg;
    func_02101bc0(data_ov004_0213e0c8, 0x50, 2);
    func_02101bc0((u8 *)data_ov004_0213e0c8 + 0x24, 0x4f, 2);
    func_02101bc0((u8 *)data_ov004_0213e0c8 + 0x48, 0x53, 2);
    func_02101bc0((u8 *)data_ov004_0213e0c8 + 0x70, 0x53, 2);
}
