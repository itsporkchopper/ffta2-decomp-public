#include "types.h"
typedef struct { u8 pad[4]; s16 id; } C;
extern void func_0203a24c(C *);
extern void func_02030454(C *);
extern void func_0202fd64(s32);
void func_02039ef8(C **l, s32 v) {
    s32 i;
    if (l == 0) return;
    i = 0;
    goto cond;
body:
    if (l[i] != 0 && v == l[i]->id) {
        func_0203a24c(l[i]);
        func_02030454(l[i]);
        l[i] = 0;
        goto out;
    }
    i++;
cond:
    if (i < 0x18) goto body;
out:
    func_0202fd64(v);
}
