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
void Auction_InitSpriteSystemTask(u8 *task) {
    u8 *spriteSystem = *(u8 **)(task + 8);
    u32 *t;
    SpriteResource_InitCacheBlocking(spriteSystem, task, func_ov004_02132fc0, func_ov004_02132fe0, func_ov004_02133008);
    SpriteAnim_InitManager(spriteSystem + 0x1ec + 0x3c00, spriteSystem);
    *(u32 *)(spriteSystem + 0x9000 + 0xd94) |= 4;
    *(void **)(spriteSystem + 0x9000 + 0xda0) = func_ov004_02133090;
    *(void **)(spriteSystem + 0x9000 + 0xda4) = func_ov004_02133028;
    *(void **)(spriteSystem + 0x9000 + 0xda8) = func_ov004_0213303c;
    *(void **)(spriteSystem + 0x9000 + 0xdac) = func_ov004_02133050;
    *(void **)(spriteSystem + 0x9000 + 0xdb0) = func_ov004_02133070;
    *(u32 **)(spriteSystem + 0xa000 + 0x4dc) = Task_Create(6, Auction_UpdateSpriteSystemTask, 0, 0xa7);
    *(u32 **)(spriteSystem + 0xa000 + 0x4e0) = Task_Create(6, Auction_DrawSpriteSystemTask, 0, 0xae);
    (*(u32 **)(spriteSystem + 0xa000 + 0x4dc))[2] = (u32)spriteSystem;
    (*(u32 **)(spriteSystem + 0xa000 + 0x4e0))[2] = (u32)spriteSystem;
    data_ov004_0213e0c0 = spriteSystem;
}
