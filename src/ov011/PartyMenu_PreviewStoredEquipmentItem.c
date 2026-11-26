#include "types.h"

typedef struct {
    u8 pad0[0x44];
    u16 h44[5];
} Obj;

typedef struct {
    Obj *o;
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
} Self;

extern void MI_CpuCopy8(void *, void *, s32);
extern void ItemInfo_PreviewEquipmentStats(void *);

void PartyMenu_PreviewStoredEquipmentItem(Self *self) {
    u16 buf[5];
    s32 i;
    MI_CpuCopy8(self->ctx->p6c->o->h44, buf, 10);
    i = 0;
    goto cond;
body:
    if (i == self->w90) {
        buf[i] = self->lo;
    }
    i++;
cond:
    if (i < 5) goto body;
    ItemInfo_PreviewEquipmentStats(buf);
}
