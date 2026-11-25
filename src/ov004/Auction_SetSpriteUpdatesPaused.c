#include "types.h"
extern u8 *gAuctionSpriteSystem;
extern void Task_Pause(u32 o);
extern void Task_Resume(u32 o);
void Auction_SetSpriteUpdatesPaused(u32 pauseUpdates) {
    u32 updateTask = *(u32 *)(gAuctionSpriteSystem + 0xa000 + 0x4dc);
    if (updateTask == 0) return;
    if (pauseUpdates != 0) {
        Task_Pause(updateTask);
    } else {
        Task_Resume(updateTask);
    }
}
