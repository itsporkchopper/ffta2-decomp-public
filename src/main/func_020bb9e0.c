#include "types.h"
extern void func_02009594(void *, u32, u32);
extern s32 func_020bb158(u32 a, u32 *out, s32 max);
extern s32 func_020bb3e4(u32 *out, s32 max, BOOL (*pred)(u32));
extern s32 func_020bb50c(u32 *out, s32 max, s32 mode);
extern s32 func_020bb714(u32 *out, s32 max);
extern s32 func_020bb8cc(u32 *out, s32 max);
extern BOOL func_020bb24c(u32);
extern BOOL func_020bb2e8(u32);
extern BOOL func_020bb32c(u32);
s32 func_020bb9e0(u32 mode, u32 a, u32 *out, s32 max) {
    if (out != 0) func_02009594(out, 0, max * 4);
    switch (mode) {
    case 0: break;
    case 1: return func_020bb158((u16)a, out, max);
    case 2: return func_020bb3e4(out, max, func_020bb24c);
    case 3: return func_020bb50c(out, max, 0);
    case 4: return func_020bb714(out, max);
    case 5: return func_020bb3e4(out, max, func_020bb2e8);
    case 6: return func_020bb50c(out, max, 1);
    case 7: return func_020bb50c(out, max, 2);
    case 8: return func_020bb8cc(out, max);
    case 9: return func_020bb3e4(out, max, func_020bb32c);
    }
    return 0;
}
