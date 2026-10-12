#include "types.h"
extern u8 *data_ov003_0213f0a0;
extern void func_020b26d8(u32 a);
extern void func_0201f188(u32 a);
extern void func_020a2d04(u32 a);
extern void func_02027e44(u32 a);
extern void func_ov003_02133760(s32 a);
extern void func_ov003_02138ea8(void);

typedef struct { u16 h; u8 pad[0xe]; u32 f10; } E;
typedef struct { u8 pad[0x1c4]; E *arr[16]; } T;
#define G ((T *)data_ov003_0213f0a0)
#define P (data_ov003_0213f0a0)
#define F(o) (*(u32 *)(P + (o)))

void func_ov003_02134248(void)
{
    s32 i;
    s32 z;
    if (F(0x160) != 0) {
        func_020b26d8(F(0x160));
        F(0x160) = 0;
    }
    if (F(0xe0) != 0) {
        func_0201f188(F(0xe0));
        F(0xe0) = 0;
    }
    if (F(0x8370) != 0) {
        func_0201f188(F(0x8370));
        F(0x8370) = 0;
    }
    func_ov003_02133760(0);
    if (F(0x8368) != 0) {
        func_020a2d04(F(0x8368));
        F(0x8368) = 0;
    }
    if (F(0xdc) != 0) {
        func_0201f188(F(0xdc));
        F(0xdc) = 0;
    }
    z = 0;
    for (i = z; i < 16; i++) {
        if (G->arr[i] != 0) {
            func_02027e44(G->arr[i]->f10);
            G->arr[i]->h = z;
            G->arr[i] = (E *)z;
        }
    }
    func_ov003_02138ea8();
    if (F(0x8360) != 0) {
        func_0201f188(F(0x8360));
        F(0x8360) = 0;
    }
}
