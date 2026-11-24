#include "types.h"
extern u32 gOsExceptionState[];
extern void OSi_ExceptionHandler(void);
typedef struct { u8 pad[0xfdc]; void (*f)(void); } S;
void OS_InitException(void) {
    u32 v = *(u32 *)0x027ffd9c;
    S *s;
    if (v >= 0x2600000 && v < 0x2800000) {
        gOsExceptionState[0] = v;
    } else {
        gOsExceptionState[0] = 0;
    }
    if (gOsExceptionState[0] == 0) {
        s = (S *)0x027e3000;
        *(void (**)(void))0x027ffd9c = OSi_ExceptionHandler;
        s->f = OSi_ExceptionHandler;
    }
    gOsExceptionState[2] = 0;
}
