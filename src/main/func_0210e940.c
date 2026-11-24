#include "types.h"

typedef struct { u8 pad[0xc]; u32 fc; u8 pad2[0x2c]; u32 f3c; } G6;
typedef struct { u32 w[10]; } W;

extern G6 gItemInfoState;
extern W data_02132ba0;
extern W data_02132b7c;
extern W data_02132b2c;
extern W data_02132b54;
extern W data_02132ae0;
extern W data_02132abc;
extern W data_02132b08;
extern u32 data_02132674[];

extern void func_02101f00(void *p, u32 a);
extern void func_0210221c(void *p, u32 a, u32 b);
extern void func_021025a8(void *p, u32 a, u32 b);
extern void func_02102954(void *p, u32 a);
extern void func_02101ea8(void *p, u32 a);
extern void func_02086118(u32 a);
extern void ResourceHeap_Free(u32 a, u32 b);
extern void func_021013f4(void);

#pragma opt_strength_reduction off
void func_0210e940(void)
{
    s32 i;
    u32 v;
    G6 *g = &gItemInfoState;
    g->f3c = 0;
    func_02101f00(&data_02132ba0, 0);
    func_0210221c(&data_02132b7c, 0, 0);
    func_021025a8(&data_02132b2c, 0, 0);
    func_021025a8(&data_02132b54, 2, 0);
    func_02102954(&data_02132ae0, 0);
    func_02101ea8(&data_02132b08, 0);
    func_0210221c(&data_02132abc, 0, 0);
    func_02086118(g->fc);
    g->fc = 0;
    i = 0;
    goto c;
b:
    v = data_02132674[i];
    if (v != 0) {
        ResourceHeap_Free(4, v);
        data_02132674[i] = 0;
    }
    i++;
c:
    if (i < 0x15) goto b;
    func_021013f4();
}
