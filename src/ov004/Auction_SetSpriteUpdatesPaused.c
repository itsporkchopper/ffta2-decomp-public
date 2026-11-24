#include "types.h"
extern u8 *data_ov004_0213e0c0;
extern void Task_Pause(u32 o);
extern void Task_Resume(u32 o);
void Auction_SetSpriteUpdatesPaused(u32 x) {
    u32 o = *(u32 *)(data_ov004_0213e0c0 + 0xa000 + 0x4dc);
    if (o == 0) return;
    if (x != 0) {
        Task_Pause(o);
    } else {
        Task_Resume(o);
    }
}
