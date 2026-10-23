#include "types.h"

extern s32 func_020bca94(void);
extern s32 func_020b5278(s32 a, s32 b);
extern s32 func_020b4e18(s32 a, s32 b);
extern s32 func_020b5980(s32 a, s32 b);
extern s32 func_0208a674(s32 a, s32 b);
extern void func_0208a6a4(s32 a, s32 b, s32 c);
extern void func_0206ece0(void);

static inline s32 z(s32 a) { return func_020b4e18(a, 6) == 0; }

void func_020955ac(void)
{
    s32 p;
    s32 r;
    s32 i;
    

    p = func_020bca94();
    i = 0;
    goto cond;
body:
    r = func_020b5278(p, 0x4a);
    if (z(r) != 0) goto next;
    if (func_020b5980(r, 1) != 0) goto next;
    r = func_020b4e18(r, 0x27);
    if (r != 0) {
        if (func_0208a674(r, 0xe) != 0) {
            func_0208a6a4(r, 0xe, 0);
        }
    }
next:
    i++;
    p += 0x48;
cond:
    if (i < 0x12) goto body;
    func_0206ece0();
}
