#include "types.h"

typedef struct {
    u32 pad[3];
    void (*cb)(u32);
} P;

typedef struct {
    u32 f0;
    u32 f4;
    u32 f8;
    u32 fc;
} G;

typedef struct {
    u8 pad[0x44];
    u32 f44;
    u8 pad2[0x4d - 0x48];
    u8 flag0 : 1;
} S;

extern G gShop;
extern S data_ov008_02139b60;
extern u32 data_ov008_02139c48[];
extern u32 data_ov008_02139c24[];
extern u32 data_ov008_02139bfc[];
extern u32 data_ov008_02139bd8[];
extern u32 data_ov008_02139bb0[];
extern u8 data_ov008_02139c6c[];

extern void func_021013f4(void);
extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern void MenuGraphics_BeginResourceLoad(void *p, u32 a, u32 b);
extern u32 MenuGraphics_FinishResourceLoad(void *p);
extern u32 func_02101f58(void *p);
extern u32 MenuGraphics_FinishTilemapLoad(void *p);
extern u32 func_021026a4(void *p);
extern u32 Mem_AllocByCategory(u32 a, u32 b);
extern void MI_CpuCopy8(u32 dst, u32 src, u32 n);
extern void func_02101df8(void *p);
extern void func_021020b0(void *p, u32 a);
extern void func_0210241c(void *p, u32 a);
extern void func_02101d4c(void *p);
extern void func_0210289c(void *p);
extern void func_ov008_021376d0(void);
extern void func_02102e30(P *p, u32 a, void *b);
extern void func_ov008_021388b0(void);
extern void func_ov008_02138168(void);
extern void func_ov008_021387d0(void);

void func_ov008_021389e8(P *p)
{
    u32 t;
    gShop.f8 = 0;
    gShop.fc = 0;
    func_021013f4();
    MI_CpuFill8(data_ov008_02139c48, 0, 0x24);
    data_ov008_02139c48[6] = -1;
    data_ov008_02139c48[7] = 5;
    MI_CpuFill8(data_ov008_02139c24, 0, 0x24);
    data_ov008_02139c24[7] = -1;
    MI_CpuFill8(data_ov008_02139bfc, 0, 0x28);
    data_ov008_02139bfc[7] = -1;
    data_ov008_02139bfc[8] = 5;
    MI_CpuFill8(data_ov008_02139bd8, 0, 0x24);
    data_ov008_02139bd8[6] = -1;
    data_ov008_02139bd8[7] = 5;
    MI_CpuFill8(data_ov008_02139bb0, 0, 0x28);
    data_ov008_02139bb0[7] = -1;
    data_ov008_02139bb0[8] = 5;
    MenuGraphics_BeginResourceLoad(data_ov008_02139c48, 0x45, 2);
    MenuGraphics_BeginResourceLoad(data_ov008_02139c24, 0x46, 2);
    MenuGraphics_BeginResourceLoad(data_ov008_02139bfc, 0x47, 2);
    MenuGraphics_BeginResourceLoad(data_ov008_02139bd8, 0x48, 2);
    MenuGraphics_BeginResourceLoad(data_ov008_02139bb0, 0x49, 2);
    for (;;) {
        if (MenuGraphics_FinishResourceLoad(data_ov008_02139c48) != 0
            && func_02101f58(data_ov008_02139c24) != 0
            && MenuGraphics_FinishTilemapLoad(data_ov008_02139bfc) != 0
            && MenuGraphics_FinishResourceLoad(data_ov008_02139bd8) != 0
            && func_021026a4(data_ov008_02139bb0) != 0) {
            break;
        }
        p->cb(1);
    }
    t = Mem_AllocByCategory(0x80, 0);
    data_ov008_02139b60.f44 = t;
    MI_CpuCopy8(data_ov008_02139bb0[6] + 0x380, t, 0x80);
    func_02101df8(data_ov008_02139c48);
    func_021020b0(data_ov008_02139c24, 0);
    func_0210241c(data_ov008_02139bfc, 0);
    func_02101d4c(data_ov008_02139bd8);
    func_0210289c(data_ov008_02139bb0);
    func_ov008_021376d0();
    func_02102e30(p, 2, data_ov008_02139c6c);
    gShop.fc = 1;
    goto cond;
body:
    func_ov008_021388b0();
    if (data_ov008_02139b60.flag0 == 1) {
        data_ov008_02139b60.flag0 = 0;
        func_ov008_02138168();
        func_ov008_021387d0();
    }
    p->cb(1);
cond:
    if (gShop.f8 == 0) goto body;
}
