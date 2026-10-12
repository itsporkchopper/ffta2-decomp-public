#include "types.h"

typedef struct { u8 pad[4]; s16 a; s16 b; u16 c; u16 d; } T;
typedef struct { u8 pad[0x6b]; u8 f6b; u8 pad2[4]; u32 f70; } O;
typedef struct { u32 pad[2]; u32 lo : 22; u32 flag : 1; u32 hi : 9; } B;
extern u8 *data_ov003_0213f0a0;
extern T *func_020b1084(void *a, u32 b, u32 c, void *d);
extern void func_020b278c(void *a, s32 b, s32 c, u32 d, u32 e);
extern B *func_020b1888(void *a, u32 b);
extern u32 func_020d0c50(u32 a);
extern void func_020b020c(void *a, u32 b, u32 c);
extern void func_020b0468(void *a, u32 b);
extern void func_020b27c4(void *a, u32 b);
extern u32 func_020b27f8(void *a, u32 b);

u32 func_ov003_02136128(O *a, u32 *b)
{
    T *t;
    u32 f;
    u32 n;
    void *h;
    u32 flag;
    switch (*b) {
    case 1:
        f = *(u32 *)(data_ov003_0213f0a0 + 0x18c);
        if (a == 0) {
            t = 0;
        } else {
            t = func_020b1084((u8 *)a + 0x24, f, 0x10, a);
        }
        func_020b278c(a, t->a, t->b, t->c, t->d);
        n = func_020d0c50(0x16);
        h = func_020b1888((u8 *)a + 0x24, 0);
        func_020b020c(h, (u16)(n + 0xfa0), 0);
        func_020b0468(h, 1);
        if (a != 0) a->f70 = 0x20000;
        func_020b27c4(a, 0x62);
        if (a != 0) a->f6b = 1;
    case 8:
        flag = 0;
        if (*(s32 *)(data_ov003_0213f0a0 + 0x8398) != -1 && *(u32 *)(data_ov003_0213f0a0 + 0x839c) != 0) flag = 1;
        func_020b1888((u8 *)a + 0x24, 0)->flag = flag;
        break;
    default:
        return func_020b27f8(a, 0);
    }
    return 0;
}
