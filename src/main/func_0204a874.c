#include "types.h"
typedef struct { u32 a, b, c, d, e, f, g, h, i; } G;
extern G data_02129960;
extern void func_020065f4(u32 a, void (*f)(void));
extern void func_02006738(u32 a);
extern void func_02003498(u32 a);
extern void func_02006768(u32 a);
extern void func_0204a418(void);
void func_0204a874(u32 on)
{
    vu16 *ime = (vu16 *)0x4000208;
    if (on) {
        if (data_02129960.i == 0) {
            *ime;
            *ime = 0;
            func_020065f4(2, func_0204a418);
            func_02006738(2);
            func_02003498(1);
            *ime;
            *ime = 1;
        }
        data_02129960.i++;
    } else {
        if (--data_02129960.i != 0) return;
        *ime;
        *ime = 0;
        func_02006768(2);
        func_02003498(0);
        *ime;
        *ime = 1;
    }
}
