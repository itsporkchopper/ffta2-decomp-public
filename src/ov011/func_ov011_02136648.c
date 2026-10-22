#include "types.h"

typedef struct {
    u32 w0;
    u16 h4;
    u16 h6;
} Ent;

typedef struct {
    u8 pad0[0x7c];
    u8 *rec;
    u8 pad80[0x1fe - 0x80];
    s16 cnt;
    u8 pad200[0x218 - 0x200];
    Ent *tab;
} Self;

extern u8 *func_ov011_021345dc(void *);
extern void func_02009594(void *, s32, s32);
extern s32 func_020b5980(u8 *, s32);
extern u32 func_020850f8(u16, s32, s32);
extern void func_020b37c4(void *, s32, s16, s32);
extern void func_020b3be0(void *, s32, s32, s32);
extern void func_ov011_02134c58(void *, s32, s32, s32);

s32 func_ov011_02136648(Self *self) {
    u8 *o;
    s32 i;
    s32 n;
    o = func_ov011_021345dc(self);
    n = 0;
    func_02009594(self->tab, 0, self->cnt * 8);
    i = 0;
    goto cond;
body:
    if (func_020b5980(o, i) != 0) {
        self->tab[n].h4 = i;
        self->tab[n].w0 = func_020850f8(self->tab[n].h4 + 0x2ee0, 0, 0);
        n++;
    }
    i++;
cond:
    if (i < self->cnt) goto body;
    func_020b37c4(self->rec, *(s16 *)(self->rec + 0x9e), (u16)n, 0);
    func_020b3be0(self->rec, 0, 0, 0);
    func_ov011_02134c58(self, n, 5, 1);
    return n;
}
