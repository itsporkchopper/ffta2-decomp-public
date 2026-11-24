#include "types.h"

typedef struct { s32 f0; s32 f4; s32 f8; } Cfg;
typedef struct { s32 f0; s32 f4; s32 f8; } Msg;
typedef struct { u8 pad[0x7c]; s32 f7c; u8 pad2[0x10]; s32 f90; } O;
extern struct { s32 f0; O *f4; } data_02131644;
extern void func_020e52fc(O *);
extern void func_020daac8(O *, s32);
extern void func_020e55f8(O *);
extern s32 UiObj_CallHandler(s32, Cfg *);
extern void func_020e605c(s32, s32);
extern s32 func_020e5c78(O *);
extern void func_020e5cb8(O *);
extern s32 Stub_ReturnZero(O *, s32);

s32 func_020dadd0(O *self, Msg *m)
{
    Cfg ca;
    Cfg cb;
    Cfg cc;
    s32 r;

    switch (m->f0) {
    case 1:
        data_02131644.f4 = self;
        func_020e52fc(self);
        self->f7c = m->f4;
        func_020daac8(self, m->f8);
        break;
    case 8:
        func_020e55f8(self);
        break;
    case 0xe:
        ca.f0 = 0xe;
        ca.f4 = m->f4;
        ca.f8 = m->f8;
        return UiObj_CallHandler(self->f7c, &ca);
    case 0xf:
        cb.f0 = 0xf;
        cb.f4 = m->f4;
        cb.f8 = m->f8;
        r = UiObj_CallHandler(self->f7c, &cb);
        if (r != 0 && self->f90 != 0) {
            func_020e605c(self->f90, (u16)r);
        }
        break;
    case 0x10:
    case 0x11:
        if (func_020e5c78(self) == 4) {
            if (((volatile Msg *)m)->f0 == 0x10) {
                cc.f0 = 0x10;
            } else {
                cc.f0 = 0x11;
            }
            cc.f4 = m->f4;
            cc.f8 = m->f8;
            if (UiObj_CallHandler(self->f7c, &cc) != 0) {
                func_020e5cb8(self);
            }
        }
        break;
    case 2:
        data_02131644.f4 = 0;
        break;
    default:
        return Stub_ReturnZero(self, 0);
    }
    return 0;
}
