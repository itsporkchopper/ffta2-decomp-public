#include "types.h"
extern u8 *gAuction;
extern BOOL MenuGraphics_FinishResourceLoad(u8 *p);
extern BOOL MenuGraphics_FinishCharacterLoad(u8 *p);
extern BOOL MenuGraphics_FinishTilemapLoad(u8 *p);
extern void MI_CpuFill8(void *p, u32 v, u32 n);
void Auction_FinishMainGraphicsLoads(u8 *task) {
    for (;;) {
        if (MenuGraphics_FinishResourceLoad(gAuction) != 0
            && MenuGraphics_FinishCharacterLoad(gAuction + 0x24) != 0
            && MenuGraphics_FinishTilemapLoad(gAuction + 0x48) != 0
            && MenuGraphics_FinishTilemapLoad(gAuction + 0x70) != 0) {
            break;
        }
        (*(void (**)(u32))(task + 0xc))(1);
    }
    MI_CpuFill8(*(void **)(gAuction + 0x88), 0, *(u32 *)(gAuction + 0x84));
}
