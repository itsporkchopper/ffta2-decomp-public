#include "types.h"

typedef struct { u8 pad[4]; s16 a; s16 b; u16 c; u16 d; } T;
typedef struct { u8 pad[0x6b]; u8 f6b; u8 pad2[4]; u32 f70; } O;
typedef struct { u8 pad[0x4c]; u32 f4c; } X;
extern u8 *data_ov003_0213f0a0;
extern T *func_020b1084(void *a, u32 b, u32 c, void *d);
extern void func_020b278c(void *a, s32 b, s32 c, u32 d, u32 e);
extern u32 func_020b1888(void *a, u32 b);
extern void func_020afd68(u32 a);
extern void func_020afb64(u32 a, u32 b);
extern void func_020afbc0(u32 a, u32 b);
extern void func_020b27c4(void *a, u32 b);
extern u32 func_020b27f8(void *a, u32 b);

u32 func_ov003_02135ff0(O *a, u32 *b)
{
    T *t;
    u32 f;
    u32 h;
    u32 flag;
    switch (*b) {
    case 1:
        f = *(u32 *)(data_ov003_0213f0a0 + 0x18c);
        if (a == 0) {
            t = 0;
        } else {
            t = func_020b1084((u8 *)a + 0x24, f, 0xf, a);
        }
        func_020b278c(a, t->a, t->b, t->c, t->d);
        if (a != 0) a->f70 = 0x20000;
        func_020b27c4(a, 0x62);
        if (a != 0) a->f6b = 1;
    case 8:
        h = func_020b1888((u8 *)a + 0x24, 0);
        flag = 0;
        if (*(u32 *)(data_ov003_0213f0a0 + 0x8398) == 3) {
            if (*(u32 *)(data_ov003_0213f0a0 + 0x839c) != 0) flag = 1;
        }
        func_020afb64(h, flag & 0xff);
        if (*(X **)(data_ov003_0213f0a0 + 0x887c) != 0) {
            func_020afbc0(h, (*(X **)(data_ov003_0213f0a0 + 0x887c))->f4c & 0xff);
        }
        if (flag != 0) {
            func_020afd68(func_020b1888((u8 *)a + 0x24, 0));
        }
        break;
    default:
        return func_020b27f8(a, 0);
    }
    return 0;
}
