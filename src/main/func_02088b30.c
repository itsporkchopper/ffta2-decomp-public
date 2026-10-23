#include "types.h"

typedef struct { u8 b0; u8 b1; } S;

extern S *func_020894a8(void);
extern void func_0208f234(void);
extern void func_02023d50(void);
extern void func_02091868(void);

void func_02088b30(void)
{
    S *s = func_020894a8();
    func_0208f234();
    if (s->b1 == 0) {
        return;
    }
    func_02023d50();
    func_02091868();
}
