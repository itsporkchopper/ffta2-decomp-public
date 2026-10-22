#include "types.h"
typedef struct { s16 a[16]; u32 b; } E;
typedef struct { u32 f0; u32 f4; u16 f8; u16 fa; u8 pad[0x14]; E e[16]; s16 c[16]; } P;
extern void func_02007b7c(void *, u32);
void func_0200a640(P *p) {
    s32 i;
    s32 j;
    p->f4 = 0;
    p->f8 = 0;
    p->fa = 0;
    p->f0 = 0;
    for (i = 0; i < 16; i++) {
        p->e[i].b = 0;
        for (j = 0; j < 16; j++) {
            p->e[i].a[j] = -1;
        }
    }
    for (j = 0; j < 16; j++) {
        p->c[j] = -1;
    }
    func_02007b7c(p, 0x280);
}
