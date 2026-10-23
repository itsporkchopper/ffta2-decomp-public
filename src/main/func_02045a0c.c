#include "types.h"
typedef struct { u8 a; u8 b; u8 pad[2]; s32 v; } E;
extern void *__alloca(u32 n);
extern s32 func_0201eb88(s32 a);
extern s32 func_020459ec(E *a, E *b);
extern void func_0208a780(void *buf, void *base, s32 size, s32 n, s32 (*cmp)(E *, E *));
#pragma opt_strength_reduction off
#pragma opt_lifetimes off
void func_02045a0c(u8 *arr, s32 n) {
    u8 work[104];
    E *tmp;
    s32 i;
    tmp = (E *)__alloca(n * 8);
    i = 0;
    goto c1;
b1:
    tmp[i].v = func_0201eb88(0);
    tmp[i].a = arr[i * 2];
    tmp[i].b = ((u8 *)((u8 *)arr + i * 2))[1];
    i++;
c1:
    if (i < n) goto b1;
    func_0208a780(work, tmp, 8, n, func_020459ec);
    i = 0;
    goto c2;
b2:
    arr[i * 2] = tmp[i].a;
    ((u8 *)((u8 *)arr + i * 2))[1] = tmp[i].b;
    i++;
c2:
    if (i < n) goto b2;
}
