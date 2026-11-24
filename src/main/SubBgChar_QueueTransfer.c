#include "types.h"
extern void TransferQueue_PushAndFree(u32, u32, u32, u32);
extern void TransferQueue_Push(u32, u32, u32, u32);
void SubBgChar_QueueTransfer(u32 k, u32 a, u32 b, u32 unused, u32 flag) {
    if (flag != 0) {
        switch (k) {
        case 0: TransferQueue_PushAndFree(0x14, b, a, unused); return;
        case 1: TransferQueue_PushAndFree(0x15, b, a, unused); return;
        case 2: TransferQueue_PushAndFree(0x16, b, a, unused); return;
        case 3: TransferQueue_PushAndFree(0x17, b, a, unused); return;
        }
    } else {
        switch (k) {
        case 0: TransferQueue_Push(0x14, b, a, unused); return;
        case 1: TransferQueue_Push(0x15, b, a, unused); return;
        case 2: TransferQueue_Push(0x16, b, a, unused); return;
        case 3: TransferQueue_Push(0x17, b, a, unused); return;
        }
    }
}
