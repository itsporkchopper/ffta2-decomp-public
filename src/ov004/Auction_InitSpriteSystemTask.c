#include "types.h"
extern void func_ov004_02133008(s32);
extern void func_ov004_02132fc0(s32);
extern void func_ov004_02132fe0(s32);
extern void func_ov004_02133090(void);
extern void func_ov004_02133028(s32);
extern void func_ov004_0213303c(s32);
extern void func_ov004_02133050(const char *, ...);
extern void func_ov004_02133070(const char *, ...);
extern void Auction_UpdateSpriteSystemTask(void *);
extern void Auction_DrawSpriteSystemTask(void *);
extern void SpriteResource_InitCacheBlocking(u8 *a, void *b, void *c, void *d, void *e);
extern void SpriteAnim_InitManager(u8 *a, u8 *b);
extern u32 *Task_Create(u32 a, void *f, u32 b, u32 c);
extern u8 *data_ov004_0213e0c0;
void Auction_InitSpriteSystemTask(u8 *p) {
    u8 *a = *(u8 **)(p + 8);
    u32 *t;
    SpriteResource_InitCacheBlocking(a, p, func_ov004_02132fc0, func_ov004_02132fe0, func_ov004_02133008);
    SpriteAnim_InitManager(a + 0x1ec + 0x3c00, a);
    *(u32 *)(a + 0x9000 + 0xd94) |= 4;
    *(void **)(a + 0x9000 + 0xda0) = func_ov004_02133090;
    *(void **)(a + 0x9000 + 0xda4) = func_ov004_02133028;
    *(void **)(a + 0x9000 + 0xda8) = func_ov004_0213303c;
    *(void **)(a + 0x9000 + 0xdac) = func_ov004_02133050;
    *(void **)(a + 0x9000 + 0xdb0) = func_ov004_02133070;
    *(u32 **)(a + 0xa000 + 0x4dc) = Task_Create(6, Auction_UpdateSpriteSystemTask, 0, 0xa7);
    *(u32 **)(a + 0xa000 + 0x4e0) = Task_Create(6, Auction_DrawSpriteSystemTask, 0, 0xae);
    (*(u32 **)(a + 0xa000 + 0x4dc))[2] = (u32)a;
    (*(u32 **)(a + 0xa000 + 0x4e0))[2] = (u32)a;
    data_ov004_0213e0c0 = a;
}
