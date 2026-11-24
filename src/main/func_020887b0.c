#include "types.h"

typedef struct { u32 pad : 9; s32 f : 1; } B;

extern s32 func_020917ec(void);
extern void *func_020bca7c(void);
extern void func_02093b84(s32 a);
extern void func_02089188(void);
extern void func_02026e88(void);
extern void func_02083d20(void);
extern void func_020cba08(void);
extern void func_02088618(void);
extern void GraphicsHeap_Shutdown(void);

void func_020887b0(void)
{
    if (func_020917ec() == 0) {
        s32 v;
        switch (((B *)func_020bca7c())->f) {
        default:
            v = 0;
            break;
        case 0:
            v = 1;
        }
        func_02093b84(v);
    }
    func_02089188();
    func_02026e88();
    func_02083d20();
    func_020cba08();
    func_02088618();
    GraphicsHeap_Shutdown();
}
