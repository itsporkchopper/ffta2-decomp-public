#include "types.h"
typedef struct { u8 pad[0x200]; s16 top; u8 pad1[0xc6]; s32 *glob; s32 *loc; } Ctx;
extern char *func_02014234(char *, s32);
void func_01ff9218(Ctx *c, char *fmt, ...) {
    s32 **ap = (s32 **)(((u32)&fmt & ~3) + 4);
    s32 i = 1;
    s32 *d;
    s32 v;
    char *p = fmt;
    goto cond;
body:
    p = func_02014234(p, '%');
    if (p == NULL) { return; }
    switch (*++p) {
    case 'd':
        ap++;
        d = ((s32 *volatile *)ap)[-1];
        d[0] = c->loc[c->top - i];
        break;
    case 'f':
        ap++;
        d = ((s32 *volatile *)ap)[-1];
        d[0] = c->loc[c->top - i];
        break;
    }
    i++;
cond:
    if (p != NULL) { goto body; }
}
