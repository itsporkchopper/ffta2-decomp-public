#include "types.h"
extern u32 data_0211ec4c[];
extern void func_02008384(void);
typedef struct { u8 pad[0xfdc]; void (*f)(void); } S;
void func_02008314(void) {
    u32 v = *(u32 *)0x027ffd9c;
    S *s;
    if (v >= 0x2600000 && v < 0x2800000) {
        data_0211ec4c[0] = v;
    } else {
        data_0211ec4c[0] = 0;
    }
    if (data_0211ec4c[0] == 0) {
        s = (S *)0x027e3000;
        *(void (**)(void))0x027ffd9c = func_02008384;
        s->f = func_02008384;
    }
    data_0211ec4c[2] = 0;
}
