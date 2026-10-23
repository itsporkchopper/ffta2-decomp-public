#include "types.h"
typedef struct N { struct N *next; u32 pad[3]; s32 f10; } N;
extern void func_0201dcb8(s32);
extern void func_0201f188(void *);
s32 func_0203a800(u8 *o) {
    N *n;
    s32 r;
    r = *(s32 *)(o + 0x2c4);
    n = *(N **)(o + 0x220);
    goto cond;
body:
    func_0201dcb8(n->f10);
    n = n->next;
cond:
    if (n != 0) goto body;
    func_0201f188(o);
    return r;
}
