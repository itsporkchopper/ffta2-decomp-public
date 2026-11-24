#include "types.h"
extern u8 *gAuction[];
extern s32 ScriptVm_ResumeAfterDelay(u32 a);
extern void ScriptVm_Destroy(u32 a);
extern void Mem_Free(void);
extern void Auction_UpdateBlinkSprites(u32 a);
void Auction_UpdateScriptAndBlinkSprites(u32 taskContext)
{
    u8 *auctionState = gAuction[2];
    if (auctionState != 0 && *(u32 *)(auctionState + 0x5c) != 0) {
        if (ScriptVm_ResumeAfterDelay(*(u32 *)(auctionState + 0x5c)) == 0) {
            ScriptVm_Destroy(*(u32 *)(gAuction[2] + 0x5c));
            Mem_Free();
            *(u32 *)(gAuction[2] + 0x5c) = 0;
        }
    }
    Auction_UpdateBlinkSprites(taskContext);
}
