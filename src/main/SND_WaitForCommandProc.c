#include "types.h"
extern u32 func_0200a310(u32);
extern u32 SND_RecvCommandReply(u32);
extern void func_0200a478(void);
void SND_WaitForCommandProc(u32 n) {
    if (func_0200a310(n)) return;
    while (SND_RecvCommandReply(0) != 0) {}
    if (func_0200a310(n)) return;
    func_0200a478();
    if (func_0200a310(n)) return;
    do {
        SND_RecvCommandReply(1);
    } while (func_0200a310(n) == 0);
}
