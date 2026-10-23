#include "types.h"
typedef struct { u8 pad[4]; s16 id; } C;
extern void func_0203a24c(C *);
extern void func_02030454(C *);
extern void func_0202fda8(s32);
void func_02039f58(C **l, C *k) {
    s32 i;
    if (l == 0 || k == 0) return;
    i = 0;
    goto cond;
body:
    if (l[i] != 0 && l[i] != k) {
        func_0203a24c(l[i]);
        func_02030454(l[i]);
        l[i] = 0;
    }
    i++;
cond:
    if (i < 0x18) goto body;
    func_0202fda8(k->id);
}
