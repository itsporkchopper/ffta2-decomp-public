#include "types.h"

typedef struct T {
    u8 pad0[0x64];
    u32 state;
} T;

typedef void (*Cb)(T *, T *);

extern struct {
    Cb cb0;
    u32 pad4;
    T **cur;
    u32 pad0c;
    u8 pad10[0x14];
    u16 f24;
    u16 f26;
    T *f28;
} data_0211e9a4;
typedef struct { u16 f0; u8 pad2[10]; Cb cb; } P;
extern P data_0211e9c8;

extern u32 func_02008b90(void);
extern T *OS_SelectThread(void);
extern u32 func_020076b0(T *);
extern void func_020076fc(T *);

void OSi_RescheduleThread(void)
{
    P *p;
    T *prev;
    T *next;

    if (*(u32 *)((u8 *)&data_0211e9a4 + 4) != 0) {
        return;
    }
    p = &data_0211e9c8;
    if (data_0211e9a4.f26 != 0 || func_02008b90() == 0x12) {
        p->f0 = 1;
        return;
    }
    prev = *data_0211e9a4.cur;
    next = OS_SelectThread();
    if (prev == next || next == 0) {
        return;
    }
    if (prev->state != 2 && func_020076b0(prev) != 0) {
        return;
    }
    if (data_0211e9a4.cb0 != 0) {
        data_0211e9a4.cb0(prev, next);
    }
    if (p->cb != 0) {
        p->cb(prev, next);
    }
    data_0211e9a4.f28 = next;
    func_020076fc(next);
}
