#include "types.h"

extern void func_02026454(void);
extern void EventScript_RequestQueueStart(void);
extern void func_020894f8(s32 a);

void func_02088798(void)
{
    func_02026454();
    EventScript_RequestQueueStart();
    func_020894f8(9);
}
