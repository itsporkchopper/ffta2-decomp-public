#include "types.h"
typedef struct { u16 key, v2, lo, hi; } N;
typedef struct { u16 n; u16 pad[7]; N e[1]; } T;
typedef struct {
    u8 pad0[0x200]; s16 pos; u8 pad1[0x12]; s16 save;
    u8 pad2[0xb]; u8 pad3; s32 pc;
} S;
extern void *__alloca(u32);
extern void func_02009650(void *, void *, u32);
extern s32 func_0203aab4(void *);

s32 func_0203a9c4(u8 *o, u32 id, s32 flag) {
    T *t = *(T **)(o + 0x2c4);
    N *e;
    N *tab;
    s32 i;
    u8 *buf;
    s32 r;
    if (t->n == 0) return 0;
    tab = t->e;
    i = 0;
loop:
        e = &tab[i];
        if (e->key == id) {
            buf = 0;
            if (flag != 0) {
                buf = __alloca(0x2dc);
                func_02009650(o, buf, 0x2dc);
            }
            *(s32 *)(o + 0x210) = e->v2 << 4;
            r = func_0203aab4(o);
            if (buf != 0) func_02009650(buf, o, 0x2dc);
            *(s16 *)(o + 0x200) = *(s16 *)(o + 0x214);
            return r;
        }
        if (id > e->key) {
            i = e->lo;
            if (i != 0xffff) goto loop;
            goto end;
        }
        i = e->hi;
        if (i != 0xffff) goto loop;
end:
    *(s16 *)(o + 0x200) = *(s16 *)(o + 0x214);
    return 0;
}
