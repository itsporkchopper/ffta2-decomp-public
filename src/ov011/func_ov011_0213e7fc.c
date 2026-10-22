#include "types.h"

typedef struct {
    u32 w0;
} Item;

typedef struct {
    u8 pad0[8];
    Item *item[0x19];
    Item *w6c;
    u8 pad70[0x608 - 0x70];
    s8 n;
    s8 cur;
} Self;

extern void func_02111490(u32);

void func_ov011_0213e7fc(Self *self, Item *p) {
    s32 i;
    if (p == 0) {
        self->w6c = 0;
        func_02111490(0);
        return;
    }
    i = 0;
    goto cond;
body:
    if (p == self->item[i]) {
        self->cur = i;
        self->w6c = self->item[self->cur];
        func_02111490(self->w6c->w0);
    }
    i++;
cond:
    if (i < self->n) goto body;
}
