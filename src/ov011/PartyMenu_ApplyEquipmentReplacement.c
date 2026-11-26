#pragma opt_lifetimes off
#include "types.h"

typedef struct {
    u8 pad0[0x44];
    u16 h44[5];
} Obj;

typedef struct {
    Obj *o;
    u8 pad4[0x66 - 4];
    u16 h66;
} P6;

typedef struct {
    u8 pad[0x6c];
    P6 *p6c;
} Ctx;

typedef struct {
    u8 pad[0x7c];
    Ctx *ctx;
    u8 pad80[0xc];
    u32 lo : 16;
    u32 hi : 16;
    u32 w90;
    u8 b94[5];
    u8 b99;
    u8 b9a;
    u8 pad9b;
    s32 f0 : 1;
    s32 f1 : 1;
} Self;

extern void func_ov011_02140f58(void *, u8, s32);
extern void *Unit_GetProperty(Obj *, s32);
extern void MI_CpuCopy8(void *, void *, s32);
extern u32 Unit_ClearEquipmentForReplacement(Obj *, u8, u16, s32);
extern void Unit_SetEquipmentSlot(Obj *, u8, u16, s32);
extern void func_ov011_02140f20(void *, u16);
extern void func_0210a748(s32);
extern void func_021116a0(Obj *, s32);

void PartyMenu_ApplyEquipmentReplacement(Self *self) {
    Obj *o;
    s32 i;
    u32 m;
    u16 save;
    u16 buf[5];

    o = self->ctx->p6c->o;
    func_ov011_02140f58(self->ctx->p6c, (u8)self->w90, 1);
    MI_CpuCopy8(Unit_GetProperty(o, 0x25), buf, 10);
    m = Unit_ClearEquipmentForReplacement(o, (u8)self->w90, (u16)self->lo, 0);
    if (m != 0) {
        i = 0;
        goto cond;
body:
        if (i != self->w90 && (m & (1 << i))) {
            save = o->h44[i];
            o->h44[i] = buf[i];
            func_ov011_02140f58(self->ctx->p6c, (u8)i, 1);
            o->h44[i] = save;
        }
        i++;
cond:
        if (i < 5) goto body;
    }
    save = self->lo;
    Unit_SetEquipmentSlot(o, (u8)self->w90, save, 0);
    func_ov011_02140f20(self->ctx->p6c, save);
    self->ctx->p6c->h66 |= (u16)m;
    func_0210a748(0);
    self->b99 = 5;
    self->b9a = 0x20;
    if (self->f1) {
        func_021116a0(o, 0);
        self->f1 = 0;
    }
}
