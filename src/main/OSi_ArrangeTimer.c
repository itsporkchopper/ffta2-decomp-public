#include "types.h"
typedef struct A {
    void (*fn)(u32);
    u32 arg;
    u32 pad[1];
    u32 fire_lo, fire_hi;
    struct A *prev;
    struct A *next;
    u32 per_lo, per_hi;
    u32 st_lo, st_hi;
} A;
extern struct { u32 pad; A *head; A *tail; } gOsAlarmState;
extern u8 gOsIrqHandlerTable[];
extern u64 OS_GetTick(void);
extern void OS_DisableIrqMask(u32);
extern void OSi_SetTimer(A *);
extern void OSi_InsertAlarm(A *, u64);
void OSi_ArrangeTimer(void) {
    A *a;
    A *n;
    void (*fn)(u32);
    u64 now;
    *(vu16 *)0x04000106 = 0;
    OS_DisableIrqMask(0x10);
    ((u32 *)gOsIrqHandlerTable)[0xffe] |= 0x10;
    now = OS_GetTick();
    a = gOsAlarmState.head;
    if (a == 0) return;
    if (now < *(u64 *)&a->fire_lo) {
        OSi_SetTimer(a);
        return;
    }
    n = a->next;
    gOsAlarmState.head = n;
    if (n == 0) {
        gOsAlarmState.tail = 0;
    } else {
        n->prev = 0;
    }
    fn = a->fn;
    if (*(u64 *)&a->per_lo == 0) {
        a->fn = 0;
    }
    if (fn != 0) {
        fn(a->arg);
    }
    if (*(u64 *)&a->per_lo != 0) {
        a->fn = fn;
        OSi_InsertAlarm(a, 0);
    }
    if (gOsAlarmState.head != 0) {
        OSi_SetTimer(gOsAlarmState.head);
    }
}
