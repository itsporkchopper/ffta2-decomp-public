#include "types.h"

typedef struct {
    u8 pad0[8];
    void *arr[1];
    u8 pad0c[0x608 - 0xc];
    s8 cnt;
} Self;

extern void func_ov011_02142aa4(void *);

void func_ov011_02140d24(Self *self) {
    s32 i = 0;
    goto c;
b:
    func_ov011_02142aa4(self->arr[i]);
    i++;
c:
    if (i < self->cnt) goto b;
}
