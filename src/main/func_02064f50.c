#include "types.h"
extern s32 func_020635d0(u32, s32);
extern s32 func_02049d5c(void);
extern s32 func_020bb9e0(u32, u32, u32 *, u32);
extern BOOL func_02062228(u32, u32);
extern s32 func_020b5424(u32, u32);
extern s32 func_02011d18(s32);
extern u8 func_020475bc(s32, s32);
/* best lives in the unused fourth argument register slot (r3 is never read) */
u8 func_02064f50(u32 a, s32 b, s32 c, s32 best)
{
    u32 arr[12];
    s32 cnt;
    s32 f1e;
    s32 i;
    s8 xo;
    s8 yo;
    s8 dx;
    s8 dy;
    s32 sum;
    if ((i = func_020635d0(a, 0x1d)) != 0) return func_02049d5c() % 4;
    f1e = func_020635d0(a, 0x1e);
    yo = 0;
    xo = 0;
    best = 0x400;
    cnt = func_020bb9e0(5, 0, arr, 12);
    i = 0;
    goto cond;
body:
    if (a != arr[i]) {
        if (f1e) {
            if (func_02062228(a, arr[i])) goto next;
        } else {
            if (!func_02062228(a, arr[i])) goto next;
        }
        {
            dx = func_020b5424(arr[i], 0x2e);
            dy = func_020b5424(arr[i], 0x2f);
            dx = dx - b;
            dy = dy - c;
            sum = func_02011d18(dx) + func_02011d18(dy);
            if (sum < best) { xo = dx; best = sum; yo = dy; }
        }
    }
next:
    i++;
cond:
    if (i < cnt) goto body;
    if (xo != 0 || yo != 0) return func_020475bc(xo, yo);
    return func_02049d5c() % 4;
}
