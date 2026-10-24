#include "types.h"

typedef struct { s32 f0; s32 f4; s32 f8; s16 fc; s16 fe; s16 f10; s16 f12; } B;
typedef struct { u8 pad[0x14]; s32 f14; u8 pad2[0x10]; s32 f28; u8 pad3[0xc]; s32 f38; } A;
extern s32 data_02132634[];
extern s32 data_0211e87c[];
extern B data_02132bc4;
extern void func_0210eed0(s32);

void func_021121f0(s32 a)
{
    if (data_02132634[10] != 0) {
        data_0211e87c[0] = a;
        return;
    }
    if (a == 0) {
        if (data_02132bc4.f8 == 0) return;
        data_02132bc4.f8 = 3;
        data_02132bc4.f10 = 0x180;
        data_02132bc4.f12 = 0x20;
        return;
    }
    switch (data_02132bc4.f8) {
    case 0:
        data_02132bc4.f0 = a;
        if (a == 3) data_02132634[5] = 0;
        data_02132bc4.f4 = 0;
        data_02132bc4.f8 = 1;
        data_02132bc4.fc = 0x180;
        data_02132bc4.fe = 0x60;
        data_02132bc4.f10 = 0x80;
        data_02132bc4.f12 = 0x80 - 0xa0;
        func_0210eed0(a);
        data_0211e87c[0] = a;
        data_02132634[14] = 1;
        return;
    case 1: case 2: case 3: case 4:
        data_02132bc4.f4 = a;
        data_02132bc4.f8 = 4;
        data_02132bc4.f10 = 0x180;
        data_02132bc4.f12 = 0x20;
        return;
    default:
        return;
    }
}
