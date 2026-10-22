#include "types.h"

typedef struct {
    u8 pad0[8];
    s32 st;
} S;

extern void func_0201dcb8(S *);
extern void func_02089438(s32);
extern void func_ov011_0214158c(S *);

void func_ov011_0214278c(S *s) {
    switch (s->st) {
    case 0:
        s->st = 3;
        break;
    case 2:
        s->st = 1;
        func_0201dcb8(s);
        func_02089438(0);
        break;
    default:
        func_ov011_0214158c(s);
        break;
    }
}
