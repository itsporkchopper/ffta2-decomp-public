#include "types.h"

typedef struct {
    u32 f0;
    s32 f4;
    u8 pad[0xa10 - 8];
    s32 fa10;
    u8 pad2[0x10];
    u8 fa24[8];
} G;

typedef struct { u32 f0; u32 f4; G *f8; } H;

extern H data_02132410;
extern void func_0210a3b0(s32);
extern u16 Pad_GetPressed(void);
extern void Sound_PlayMenuEffect(s32);

#pragma opt_common_subs off
#pragma opt_loop_invariants off
void ItemMenu_MoveCategorySelection(s32 a, s32 b)
{
    s32 arr[8];
    s32 f;
    s32 cur;
    u8 n;
    G *g;
    s32 i;
    cur = 0;
    n = 0;
    f = 1;
    if (data_02132410.f8->f4 == 2) func_0210a3b0(10);
    i = 0;
    goto cond;
body:
    g = data_02132410.f8;
    if (g->fa24[i] == 0) {
        arr[n] = i;
        if (i == g->fa10) cur = n;
        n++;
    }
    i++;
cond:
    if (i < 8) goto body;
    if (n <= 1) return;
    if (b != -1) {
        if (cur == b) {
            f = 0;
        } else {
            data_02132410.f8->fa10 = arr[b];
        }
    } else if (a != 0) {
        if (cur != 0) {
            data_02132410.f8->fa10 = arr[cur - 1];
        } else if ((Pad_GetPressed() & 0x20) == 0) {
            f = 0;
        } else {
            data_02132410.f8->fa10 = arr[n - 1];
        }
    } else {
        if (cur < n - 1) {
            data_02132410.f8->fa10 = arr[cur + 1];
        } else if ((Pad_GetPressed() & 0x10) == 0) {
            f = 0;
        } else {
            data_02132410.f8->fa10 = arr[0];
        }
    }
    if (f == 0) return;
    Sound_PlayMenuEffect(8);
}
