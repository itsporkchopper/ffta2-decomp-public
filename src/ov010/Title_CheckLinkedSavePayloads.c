#include "types.h"

typedef struct {
    u8 pad[7];
    s8 b7;
    u8 pad8[0x26 - 8];
    s8 b26;
    u8 pad27[0x2c - 0x27];
} S;

typedef struct {
    u8 pad[0x2c];
    S s[4];
    u8 padend[0xdc - 0x2c - 4 * 0x2c];
} E;

extern s32 func_0210d9f0(void *a);
extern void *func_0210da74(void);
extern s32 func_0210d52c(void *a, void *b, void *c);
extern s32 func_0210d550(void *a);
extern s32 func_0210d59c(void *a, u32 b);
extern s32 func_0210d674(void *a, u32 b);
extern s32 func_0210d93c(void *a, void *b, void *c, void *d);
extern s32 func_0210da84(void *a, void *b, void *c, void *d);

u32 Title_CheckLinkedSavePayloads(void *a, void *b)
{
    u8 *p;
    E *e;
    S *s;
    s32 i;

    if (func_0210d9f0(b) == 0) {
        return 1;
    }
    p = func_0210da74();
    if (func_0210d52c(a, p, b) == 1) {
        return 1;
    }
    e = (E *)p + func_0210d550(p);
    if (func_0210d59c(e, 0) == 0) {
        return 1;
    }
    i = func_0210d674(e, 2);
    if (i < 0) {
        return 1;
    }
    s = &e->s[i];
    if (func_0210d93c(a, i, p + 0x1b8, b) != 0) {
        return 1;
    }
    if (s->b7 < 0) {
        return 1;
    }
    if (func_0210da84(a, s->b7, p + 0x35c0, b) != 0) {
        return 1;
    }
    if (s->b26 != 2) {
        return 1;
    }
    return 0;
}
