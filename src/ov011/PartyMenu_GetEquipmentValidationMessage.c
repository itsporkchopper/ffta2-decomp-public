#include "types.h"

typedef struct {
    u8 pad[0x7c];
    u8 *ctx;
    u8 pad80[0xc];
    u32 lo : 16;
    u32 b16 : 1;
    u32 w90;
} Self;

typedef struct {
    u16 id;
    u8 a;
    u8 b;
} Buf;

extern s32 Unit_CheckEquipmentCandidate(void *, void *, u32, u32 *);
extern s32 PartyMenu_SelectItemValidationMessageId(s32, u16);

s32 PartyMenu_GetEquipmentValidationMessage(Self *self) {
    Buf buf;
    if (self->b16) {
        return 0xcb73;
    }
    buf.id = self->lo;
    buf.a = 0;
    buf.b = 1;
    return PartyMenu_SelectItemValidationMessageId(
        Unit_CheckEquipmentCandidate(**(void ***)(self->ctx + 0x6c), &buf, (u8)self->w90, 0),
        (u16)self->lo);
}
