#include "types.h"

typedef struct {
    u32 w0;
} Item;

typedef struct {
    u8 pad0[8];
    Item *item[0x19];
    Item *w6c;
    u8 pad70[0xcc - 0x70];
    s32 wcc;
    u8 padd0[0x5ec - 0xd0];
    u16 h5ec;
    u8 pad5ee[0x608 - 0x5ee];
    s8 n;
    s8 cur;
    u8 pad60a[0x620 - 0x60a];
    s32 pad620 : 6;
    s32 f6 : 1;
} Self;

extern s32 func_020e1190(void);
extern s32 func_020e115c(void);
extern s32 func_02112334(void);
extern BOOL func_ov011_0213e868(Self *, s32);
extern BOOL func_ov011_0213e8f8(Self *, s32);
extern void func_ov011_0213e7fc(Self *, Item *);
extern void func_ov011_021429cc(Item *);
extern s32 func_0205395c(s32);
extern void Obj_ClearCurrentById(s32);
extern void func_020a2ae8(s32);

s32 func_ov011_0213e984(Self *self, u32 keys, s32 flag) {
    s32 r4 = 0;
    s32 r5 = 0;
    if (func_020e1190() == 0) {
        if (func_020e115c() == 0) {
            return 0xb;
        }
    }
    if (!self->f6) {
        return 0xb;
    }
    if (func_02112334() == 1) {
        return 0xb;
    }
    if (self->h5ec == 6 || self->h5ec == 5 || self->h5ec == 3 || self->h5ec == 0x14) {
        r5 = 1;
    }
    if (keys & 0x100) {
        r4 = func_ov011_0213e868(self, r5);
    } else if (keys & 0x200) {
        r4 = func_ov011_0213e8f8(self, r5);
    }
    if (r4 != 0) {
        func_ov011_0213e7fc(self, self->item[self->cur]);
        if (flag != 0) {
            func_ov011_021429cc(self->w6c);
        }
        if (self->wcc != -1) {
            if (func_0205395c(self->wcc) != 0) {
                Obj_ClearCurrentById(self->wcc);
            }
        }
        func_020a2ae8(8);
        return 0x11;
    }
    return 0xb;
}
