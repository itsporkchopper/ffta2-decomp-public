#include "types.h"

typedef struct {
    u8 pad0[0x7c];
    u32 **obj;
    void *h;
    u8 pad84[0x500 - 0x84];
    u8 pad500[0x9a];
    u16 h59a;
    u8 pad59c[4];
    u32 fl;
} Self;

extern s32 Obj_GetStateById(void *);
extern u32 Pad_GetRepeat(void);
extern s32 func_ov011_0213ea98(void *, u16);
extern s32 func_0205395c(void *);
extern void Obj_ClearCurrentById(void *);
extern u16 func_02053aa8(void *);
extern void func_020a2ae8(s32);
extern void Obj_RequestCloseById(void *);
extern void func_ov011_0213fd48(void *, s32);
extern void Obj_DestroyById(void *);

s32 func_ov011_0213384c(Self *self) {
    switch (Obj_GetStateById(self->h)) {
    case 3:
        if (func_ov011_0213ea98(self->obj, Pad_GetRepeat() & 0x300) == 0x11) {
            self->obj[0][2] = 0x15;
            if (func_0205395c(self->h) != 0) {
                Obj_ClearCurrentById(self->h);
            }
            return 7;
        }
        break;
    case 7:
        self->h59a = func_02053aa8(self->h);
        if (func_0205395c(self->h) != 0) {
            Obj_ClearCurrentById(self->h);
        }
        if (self->h59a != 0xe) {
            return 3;
        }
        self->fl |= 2;
        func_020a2ae8(1);
        Obj_RequestCloseById(self->h);
        func_ov011_0213fd48(self->obj, 2);
        break;
    case 9:
        self->h59a = 0;
        if (func_0205395c(self->h) != 0) {
            Obj_ClearCurrentById(self->h);
        }
        Obj_RequestCloseById(self->h);
        break;
    case 5:
        Obj_DestroyById(&self->h);
        return self->h59a != 0xe ? 2 : 6;
    }
    return 1;
}
