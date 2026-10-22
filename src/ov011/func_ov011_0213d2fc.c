#include "types.h"

typedef struct {
    u8 pad0[0x88];
    void *p88[16];
} Self;

extern void func_020b26d8(void *);
extern void func_020b1fdc(void *);

void func_ov011_0213d2fc(Self *self) {
    s32 i = 0;
    goto cond;
body:
    if (self->p88[i] != 0) {
        if (i == 15) {
            func_020b26d8(self->p88[i]);
        } else {
            func_020b1fdc(self->p88[i]);
        }
    }
    i++;
cond:
    if (i < 16) goto body;
}
