#include "types.h"

typedef struct {
    u8 pad0[0x5ec];
    u16 h5ec;
} Rec;

typedef struct {
    u8 pad0[0x7c];
    void *map;
    u8 pad80[4];
    Rec *rec;
    u8 pad88[0x200 - 0x88];
    u16 h200;
    u8 pad202[0x208 - 0x202];
    s32 w208;
    s32 w20c;
} Self;

extern u32 func_0201ead8(void);
extern u32 func_0201eae8(void);
extern u32 func_0201eac8(void);
extern u32 func_020ca450(void);
extern s32 func_020e0cc0(s32);
extern s32 func_020b472c(void *, u32, u32, u32, u32);
extern void func_020e0c78(s32, s32);
extern void func_020a2ae8(s32);
extern void func_020b3630(void *, u32);

void func_ov011_021383ac(Self *self) {
    u32 b;
    u32 a;
    u32 c;
    u32 d;
    u16 h;
    a = func_0201ead8();
    b = func_0201eae8();
    c = func_0201eac8();
    d = func_020ca450();
    if (d & 2) {
        if (func_020e0cc0(0x49) == 3) {
            a = 0x100;
        } else if (func_020e0cc0(0x41) == 3) {
            a = 2;
        } else if (func_020e0cc0(0x20) == 3) {
            a = 0x800;
        } else if (func_020e0cc0(0x25) == 3) {
            b = 0x100;
        }
    }
    if (func_020b472c(self->map, a, b, c, d) != 0) {
        return;
    }
    if (a & 0x800) {
        func_020e0c78(0x20, 1);
        func_020a2ae8(8);
        func_020b3630(self->map, 0x8003);
        return;
    }
    h = self->rec->h5ec;
    if (h == 0xf) {
        if (self->w208 != 0x65) {
            if (self->w208 != 0x60 && self->w208 != 0x61 && self->w208 != 0x62) {
                return;
            }
            if (!(b & 0x300)) {
                return;
            }
            self->h200 = b;
            func_020b3630(self->map, 0x8004);
            return;
        }
    } else {
        if (h != 0xd) {
            return;
        }
        if (self->w20c == -1) {
            return;
        }
    }
    if (a & 0x100) {
        func_020a2ae8(8);
        func_020b3630(self->map, 0x8002);
        return;
    }
    if (h != 0xd) {
        return;
    }
    if (!(a & 0x200)) {
        return;
    }
    func_020b3630(self->map, 0x8005);
}
