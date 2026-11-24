#include "types.h"
extern u32 data_ov004_0213e0c0;
extern s32 Auction_AllocateSpritePrimaryBuffer(s32 x);
extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern u32 *Task_Create(u32 a, void *f, u32 b, u32 c);
extern void Auction_InitSpriteSystemTask(void *);
void Auction_CreateSpriteSystem(void) {
    s32 spriteSystem;
    data_ov004_0213e0c0 = 0;
    spriteSystem = Auction_AllocateSpritePrimaryBuffer(0xa4e4);
    MI_CpuFill8((void *)spriteSystem, 0, 0xa4e4);
    Task_Create(6, Auction_InitSpriteSystemTask, 0x1000, 0xa7)[2] = spriteSystem;
}
