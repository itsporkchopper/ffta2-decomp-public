#include "types.h"
extern struct { u8 pad[0x1b0]; s32 f1b0; s32 f1b4; s32 f1b8; s32 f1bc; s32 f1c0; s32 f1c4; } data_02130510;
extern void MenuGraphics_ClearStatusTextObject(void);
extern void func_020ada80(void);
void func_020ac4c8(s32 a) {
    switch (a) {
    case 0:
        data_02130510.f1b8 = 0x1000;
        data_02130510.f1bc = 0x500;
        data_02130510.f1c0 = 0x2000;
        data_02130510.f1c4 = 0x200;
        break;
    case 1:
        data_02130510.f1b8 = 0x2000;
        data_02130510.f1bc = 0;
        data_02130510.f1c0 = 0x2000;
        data_02130510.f1c4 = 0;
        break;
    }
    data_02130510.f1b0 = 2;
    MenuGraphics_ClearStatusTextObject();
    func_020ada80();
    data_02130510.f1b4 = 0;
}
