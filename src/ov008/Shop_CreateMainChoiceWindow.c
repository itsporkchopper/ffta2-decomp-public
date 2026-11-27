#include "types.h"

typedef struct {
    u32 w0;
    u32 w4;
    u32 w8;
    u32 wc;
    u32 w10;
    s16 h14;
    s16 h16;
    u8 pad18[2];
    u8 b1a;
    u8 b1b;
    u8 pad1c[4];
    u32 w20;
    u32 w24;
    u8 pad28[0x10];
    u8 b38;
    u8 pad39[0xf];
    u32 w48;
} B;

typedef struct {
    u8 b0;
    u8 pad1[3];
    u32 w[5];
    u8 pad18[0x3ec];
    u8 x[0x10c];
} A;

extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern u32 SaveData_GetFlag(u32 a);
extern u32 Msg_GetString(u32 a, u32 b, void *c);
extern u32 Obj_CreateListWindow(void *b, void *a);
extern void Obj_DisableChoiceById(u32 a, u32 b);
extern void Obj_RequestOpenById(u32 a);

void Shop_CreateMainChoiceWindow(u32 *out, u32 arg)
{
    B b;
    A a;

    MI_CpuFill8(&b, 0, 0x4c);
    b.w24 = 0;
    b.w4 = 1;
    b.w8 = 2;
    b.wc = 2;
    b.h14 = 0;
    b.h16 = -6;
    b.b1b = arg;
    b.b1a = 3;
    b.w20 = 10;
    b.b38 = 0x48;
    if (SaveData_GetFlag(0x4c) == 1) {
        if (SaveData_GetFlag(0x30) == 0) {
            b.w48 |= 8;
        }
    }
    MI_CpuFill8(&a, 0, 0x510);
    a.b0 = 3;
    a.w[0] = Msg_GetString(0x5e2b, 0, a.x);
    a.w[1] = Msg_GetString(0x5e2c, 0, a.x);
    a.w[2] = Msg_GetString(0x5e2d, 0, a.x);
    if (SaveData_GetFlag(0x4c) == 1) {
        b.b1a = 5;
        a.b0 = 5;
        a.w[3] = Msg_GetString(0x5e2e, 0, a.x);
        a.w[4] = Msg_GetString(0x5e2f, 0, a.x);
    }
    *out = Obj_CreateListWindow(&b, &a);
    if (SaveData_GetFlag(0x4c) == 1 && SaveData_GetFlag(0x30) == 0) {
        Obj_DisableChoiceById(*out, 0);
        Obj_DisableChoiceById(*out, 1);
        Obj_DisableChoiceById(*out, 2);
        Obj_DisableChoiceById(*out, 4);
    }
    Obj_RequestOpenById(*out);
}
