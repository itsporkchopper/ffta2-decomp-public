#include "types.h"

typedef struct { u8 pad[0xac]; u8 st; u8 pad2[3]; s32 fb0; s32 fb4; s32 fb8; } O;
typedef struct { s32 f0; s32 f4; s32 f8; } Msg;
extern struct { u8 pad[0x3c]; O *f3c; } data_02131644;
extern const char data_0211aff8[];
extern char abs_00000172[];
extern void func_020e52fc(O *);
extern void MI_CpuCopy8(s32, void *, s32);
extern void func_020d0c20(u16, s32);
extern void func_020d0c78(s32, s32);
extern s32 func_020e501c(const char *, s32, O *);
extern void func_020db480(O *);
extern s32 func_020e55f8(O *);
extern void func_020e50b8(s32);
extern s32 func_020e50ec(s32);
extern void func_020b26d8(O *);
extern s32 Stub_ReturnZero(O *, s32);

s32 func_020db730(O *self, Msg *m)
{
    switch (m->f0) {
    case 1:
        func_020e52fc(self);
        self->st = 0;
        MI_CpuCopy8(m->f4, (u8 *)self + 0xb8, 8);
        self->fb0 = m->f8;
        if (self->fb0 == 0) {
            func_020d0c20(self->fb8 + 0x654, 1);
            func_020d0c78((s32)abs_00000172, (u8)self->fb8);
        }
        self->fb4 = func_020e501c(data_0211aff8, 3, self);
        data_02131644.f3c = self;
        break;
    case 7:
        if (self->st == 0) {
            func_020db480(self);
            self->st = 1;
        } else {
            if (self->fb4 != 0) {
                func_020e50b8(self->fb4);
                self->fb4 = 0;
            }
            func_020b26d8(self);
            self->st = 3;
        }
        break;
    case 8:
        if (self->st == 1) {
            if (func_020e55f8(self) != 0) {
                if (self->fb4 != 0) {
                    self->fb4 = func_020e50ec(self->fb4);
                }
                if (self->fb4 != 0) {
                    self->st = 2;
                } else {
                    func_020b26d8(self);
                    self->st = 3;
                }
            }
        }
        break;
    case 2:
        data_02131644.f3c = 0;
        break;
    default:
        return Stub_ReturnZero(self, 0);
    }
    return 0;
}
