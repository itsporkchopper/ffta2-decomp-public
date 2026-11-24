#include "types.h"
extern void (*FifoRecvCallbackTable[])(u32, u32, u32);
extern u32 OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(u32);
typedef struct { u32 tag : 5; u32 error : 1; u32 data : 26; } W;
void PXIi_HandlerRecvFifoNotEmpty(void) {
    W message;
    vu16 *fifoControl = (vu16 *)0x4000184;
    for (;;) {
        s32 status;
        u32 savedInterrupts;
        if (*fifoControl & 0x4000) {
            *fifoControl |= 0xc000;
            status = -3;
        } else {
            savedInterrupts = OS_DisableInterrupts();
            if (*fifoControl & 0x100) {
                OS_RestoreInterrupts(savedInterrupts);
                status = -4;
            } else {
                *(u32 *)&message = *(vu32 *)0x4100000;
                OS_RestoreInterrupts(savedInterrupts);
                status = 0;
            }
        }
        if (status == -4) return;
        if (status == -3) continue;
        if (message.tag == 0) continue;
        if (FifoRecvCallbackTable[message.tag] != 0) {
            FifoRecvCallbackTable[message.tag](message.tag, message.data, message.error);
            continue;
        }
        if (message.error != 0) continue;
        message.error = 1;
        if (*fifoControl & 0x4000) {
            *fifoControl |= 0xc000;
        } else {
            savedInterrupts = OS_DisableInterrupts();
            if (*fifoControl & 2) {
                OS_RestoreInterrupts(savedInterrupts);
            } else {
                *(u32 *)(fifoControl + 2) = *(u32 *)&message;
                OS_RestoreInterrupts(savedInterrupts);
            }
        }
    }
}
