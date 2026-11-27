#include "types.h"

extern u8 *func_020bd270(void);
extern void func_020bd3a0(s32 v);
extern void func_020bd3c0(s32 v);
extern void func_020bd3e0(s32 v);
extern void func_020bd400(s32 v);

void UiWindow_ApplySavedCounterAdjustment(u8 *self, u32 idx)
{
    u8 a;
    u8 b;
    s32 r;
    u32 v;

    switch (idx) {
    case 0:
        a = self[0xb];
        b = self[0xc];
        v = func_020bd270()[0x25e4];
        break;
    case 1:
        a = self[0xd];
        b = self[0xe];
        v = func_020bd270()[0x25e5];
        break;
    case 2:
        a = self[0xf];
        b = self[0x10];
        v = func_020bd270()[0x25e6];
        break;
    case 3:
        a = self[0x11];
        b = self[0x12];
        v = func_020bd270()[0x25e7];
        break;
    }
    switch (a) {
    case 0:
        r = b - v;
        break;
    case 1:
        r = b;
        break;
    case 2:
        r = -b;
        break;
    }
    switch (idx) {
    case 0:
        func_020bd3a0(r);
        break;
    case 1:
        func_020bd3c0(r);
        break;
    case 2:
        func_020bd3e0(r);
        break;
    case 3:
        func_020bd400(r);
        break;
    }
}
