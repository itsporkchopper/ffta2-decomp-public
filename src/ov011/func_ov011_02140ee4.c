#include "types.h"

typedef struct {
    u8 pad0[8];
    void *arr[1];
    u8 pad0c[0x608 - 0xc];
    s8 cnt;
} Self;

extern void func_ov011_02140e7c(void *, s32);

void func_ov011_02140ee4(Self *self) {
    s32 i = 0;
    goto c;
b:
    func_ov011_02140e7c(self->arr[i], 0);
    i++;
c:
    if (i < self->cnt) goto b;
}
