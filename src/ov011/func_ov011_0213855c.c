#include "types.h"

typedef struct {
    u8 pad0[0x204];
    s32 w204;
    u8 pad208[0x21c - 0x208];
    s32 lo : 12;
    s32 f12 : 1;
} Self;

extern u8 *func_ov011_021345dc(Self *);
extern void func_02112360(void);
extern void func_02009650(void *, void *, s32);
extern u16 func_02111624(void);
extern void func_0211173c(void *);

void func_ov011_0213855c(Self *self) {
    u8 *o = func_ov011_021345dc(self);
    u16 buf[5];
    s32 i;
    if (self->f12) {
        return;
    }
    if (o == 0) {
        return;
    }
    func_02112360();
    func_02009650(o + 0x44, buf, 10);
    i = 0;
    goto cond;
body:
    if (i == self->w204) {
        buf[i] = func_02111624();
        goto done;
    }
    i++;
cond:
    if (i < 5) goto body;
done:
    func_0211173c(buf);
}
