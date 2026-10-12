#include "types.h"

typedef struct { u32 a, b, c, type; } ElemB;
typedef struct { u32 a, b, c; } ElemA;
typedef struct {
    u32 f0;
    u32 f4;
    u32 f8;
    ElemA *a;
    u32 capA;
    u32 na;
    ElemB *b;
    u32 capB;
    u32 nb;
} Ctx;
extern Ctx *data_027e1070;
extern void func_0208610c(void *);
extern void func_02041884(void);

void func_ov000_01ffb324(void) {
    if (data_027e1070 != NULL) {
        if (data_027e1070->f0 != 0) {
            func_0208610c((void *)data_027e1070->f0);
        }
        if (data_027e1070->a != NULL) {
            func_0208610c(data_027e1070->a);
        }
        if (data_027e1070->b != NULL) {
            func_0208610c(data_027e1070->b);
        }
        func_0208610c(data_027e1070);
    }
    func_02041884();
}
