#include "types.h"
typedef struct { u8 pad[0xd]; u8 st; u8 pad2[2]; s32 f10; } O;
typedef struct { u8 pad[8]; O *o; } R;
extern struct { u32 f0; R *f4; u32 f8, fc, f10, f14; } data_0212eff8;
extern s32 func_0201ead8(void);
extern u32 func_020ca450(void);
extern void func_0201b2b4(s32 a);
extern void func_02003608(s32 a, s32 b);
extern void func_020894f8(s32 a);
extern void func_0206f9f4(void);
extern void func_02024f18(void);
extern BOOL func_0209c640(void);
extern s32 func_0206fa20(void);
extern s32 func_02025044(void);
extern void func_020991a8(R *r);
extern void func_0201dcb8(R *r);
void func_0209c73c(R *r)
{
    O *o = r->o;
    s32 v;
    if (o == 0) return;
    switch (o->st) {
    case 0:
        v = func_0201ead8();
        if (func_020ca450() & 2) v = 1;
        if (v & 3) o->st = 1;
        return;
    case 1:
        o->f10 = 0x10;
        o->st = 2;
        return;
    case 2:
        func_0201b2b4(o->f10 * 127 / 16);
        func_02003608(0x0400006c, o->f10 - 0x10);
        if (o->f10 > 0) {
            o->f10--;
            return;
        }
        data_0212eff8.f0 = 1;
        if (data_0212eff8.f14 != 0) {
            func_020894f8(0);
            o->st = 4;
            return;
        }
        func_0206f9f4();
        func_02024f18();
        o->st = 3;
        return;
    case 3:
        if (func_0209c640() == 0) return;
        if (func_0206fa20() == 0) return;
        if (func_02025044() == 0) return;
        func_020894f8(0);
        o->st = 4;
        return;
    case 4:
        break;
    case 5:
        func_020991a8(r);
        func_0201dcb8(r);
        data_0212eff8.f4 = 0;
        return;
    }
}
